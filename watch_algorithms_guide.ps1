$ErrorActionPreference = "Stop"

$root = $PSScriptRoot
$generator = Join-Path $root "update_algorithms_guide.py"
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
    $lastChange = $null

    while ($true) {
        $event = Wait-Event -Timeout 1
        if ($event) {
            if ($sourceIdentifiers -contains $event.SourceIdentifier) {
                $lastChange = Get-Date
            }
            Remove-Event -EventIdentifier $event.EventIdentifier
        }

        foreach ($queuedEvent in @(Get-Event)) {
            if ($sourceIdentifiers -contains $queuedEvent.SourceIdentifier) {
                $lastChange = Get-Date
            }
            Remove-Event -EventIdentifier $queuedEvent.EventIdentifier
        }

        if ($lastChange -and ((Get-Date) - $lastChange).TotalMilliseconds -ge 1000) {
            Write-Host "C++ file change detected; regenerating the algorithm guide."
            & $python $generator
            if ($LASTEXITCODE -ne 0) {
                Write-Error "Guide generation failed with exit code $LASTEXITCODE."
            }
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
