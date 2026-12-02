/*
 * File: critical_connections.cpp
 * Description: Finds all bridges in an undirected network using Tarjan's
 *              discovery-time and low-link values.
 *
 * Time Complexity: O(V + E) - each vertex and connection is processed once.
 * Space Complexity: O(V + E) - adjacency list, discovery arrays, and DFS stack.
 *
 */

#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

class Solution {
    int timer;
    vector<int> discovery;
    vector<int> low;

    void dfs(int u, int parent, const vector<vector<int>>& adjacency,
             vector<vector<int>>& bridges) {
        discovery[u] = low[u] = ++timer;

        for (int v : adjacency[u]) {
            if (discovery[v] == -1) {
                dfs(v, u, adjacency, bridges);
                low[u] = min(low[u], low[v]);

                if (low[v] > discovery[u]) {
                    bridges.push_back({u, v});
                }
            } else if (v != parent) {
                low[u] = min(low[u], discovery[v]);
            }
        }
    }

public:
    vector<vector<int>> criticalConnections(
        int n, vector<vector<int>>& connections) {
        vector<vector<int>> adjacency(n);
        for (const vector<int>& connection : connections) {
            int u = connection[0];
            int v = connection[1];
            adjacency[u].push_back(v);
            adjacency[v].push_back(u);
        }

        timer = 0;
        discovery.assign(n, -1);
        low.assign(n, 0);

        vector<vector<int>> bridges;
        for (int u = 0; u < n; u++) {
            if (discovery[u] == -1) {
                dfs(u, -1, adjacency, bridges);
            }
        }
        return bridges;
    }
};

int main() {
    Solution solution;

    vector<vector<int>> connections1 = {
        {0, 1}, {1, 2}, {2, 0}, {1, 3}
    };
    vector<vector<int>> bridges1 =
        solution.criticalConnections(4, connections1);
    cout << "Example 1:";
    for (const vector<int>& bridge : bridges1) {
        cout << " [" << bridge[0] << ',' << bridge[1] << ']';
    }
    cout << '\n';

    vector<vector<int>> connections2 = {{0, 1}};
    vector<vector<int>> bridges2 =
        solution.criticalConnections(2, connections2);
    cout << "Example 2:";
    for (const vector<int>& bridge : bridges2) {
        cout << " [" << bridge[0] << ',' << bridge[1] << ']';
    }
    cout << '\n';

    return 0;
}
