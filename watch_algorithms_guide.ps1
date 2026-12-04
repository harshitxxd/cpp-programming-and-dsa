$ErrorActionPreference = "Stop"

$root = $PSScriptRoot
$generator = Join-Path $root "update_algorithms_guide.py"
$detailGenerator = Join-Path $root "generate_algorithm_details.py"
$pythonCommand = Get-Command python -ErrorAction Stop
$python = $pythonCommand.Source
$watcher = New-Object System.IO.FileSystemWatcher
$watcher.Path = $root
$watcher.Filter = "*.cpp"
$watcher.IncludeSubdirectories = $true
$watcher.NotifyFilter = [System.IO.NotifyFilters]::FileName `
    -bor [System.IO.NotifyFilters]::LastWrite `
    -bor [System.IO.NotifyFilters]::DirectoryName

$sourceIdentifiers = @(
    "AlgorithmsGuide.Created",
    "AlgorithmsGuide.Changed",
    "AlgorithmsGuide.Deleted",
    "AlgorithmsGuide.Renamed"
)

try {
    Register-ObjectEvent -InputObject $watcher -EventName Created `
        -SourceIdentifier $sourceIdentifiers[0] | Out-Null
    Register-ObjectEvent -InputObject $watcher -EventName Changed `
        -SourceIdentifier $sourceIdentifiers[1] | Out-Null
    Register-ObjectEvent -InputObject $watcher -EventName Deleted `
        -SourceIdentifier $sourceIdentifiers[2] | Out-Null
    Register-ObjectEvent -InputObject $watcher -EventName Renamed `
        -SourceIdentifier $sourceIdentifiers[3] | Out-Null

    $watcher.EnableRaisingEvents = $true

    & $python $generator
    if ($LASTEXITCODE -ne 0) {
        throw "Initial guide generation failed with exit code $LASTEXITCODE."
    }

    Write-Host "Watching C++ files under $root"
    Write-Host "Changed C++ files use local Ollama for supplemental explanations."
    $lastChange = $null
    $hasSourceChanges = $false
    $pendingSourcePaths = @{}

    while ($true) {
        $event = Wait-Event -Timeout 1
        if ($event) {
            if ($sourceIdentifiers -contains $event.SourceIdentifier) {
                $lastChange = Get-Date
                $hasSourceChanges = $true
                $sourcePath = $event.SourceEventArgs.FullPath
                if (
                    $sourcePath -and
                    [System.IO.Path]::GetExtension($sourcePath) -ieq ".cpp" -and
                    (Test-Path -LiteralPath $sourcePath -PathType Leaf)
                ) {
                    $pendingSourcePaths[$sourcePath] = $true
                }
            }
            Remove-Event -EventIdentifier $event.EventIdentifier
        }

        foreach ($queuedEvent in @(Get-Event)) {
            if ($sourceIdentifiers -contains $queuedEvent.SourceIdentifier) {
                $lastChange = Get-Date
                $hasSourceChanges = $true
                $sourcePath = $queuedEvent.SourceEventArgs.FullPath
                if (
                    $sourcePath -and
                    [System.IO.Path]::GetExtension($sourcePath) -ieq ".cpp" -and
                    (Test-Path -LiteralPath $sourcePath -PathType Leaf)
                ) {
                    $pendingSourcePaths[$sourcePath] = $true
                }
            }
            Remove-Event -EventIdentifier $queuedEvent.EventIdentifier
        }

        if ($lastChange -and ((Get-Date) - $lastChange).TotalMilliseconds -ge 1000) {
            $sourcePaths = @($pendingSourcePaths.Keys)
            if ($sourcePaths.Count -gt 0) {
                Write-Host "C++ source change detected; generating explanations locally."
                & $python $detailGenerator @sourcePaths
                if ($LASTEXITCODE -ne 0) {
                    Write-Warning "One or more AI explanations failed; see the error above."
                }
            }
            elseif ($hasSourceChanges) {
                Write-Host "C++ source removal or rename detected; refreshing the index."
                & $python $generator
                if ($LASTEXITCODE -ne 0) {
                    Write-Warning "Source index generation failed with exit code $LASTEXITCODE."
                }
            }

            $pendingSourcePaths.Clear()
            $hasSourceChanges = $false
            $lastChange = $null
        }
    }
}
finally {
    $watcher.EnableRaisingEvents = $false
    foreach ($sourceIdentifier in $sourceIdentifiers) {
        Unregister-Event -SourceIdentifier $sourceIdentifier `
            -ErrorAction SilentlyContinue
    }
    $watcher.Dispose()
}
