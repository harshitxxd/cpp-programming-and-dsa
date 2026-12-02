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
    int time;
    vector<int> dt;
    vector<int> low;

    void dfs(int u, int parU, const vector<vector<int>>& adj,
             vector<vector<int>>& cc) {
        dt[u] = low[u] = ++time;

        for (int v : adj[u]) {
            if (dt[v] == -1) {
                dfs(v, u, adj, cc);
                low[u] = min(low[u], low[v]);

                if (low[v] > dt[u]) {
                    cc.push_back({u, v});
                }
            } else if (v != parU) {
                low[u] = min(low[u], dt[v]);
            }
        }
    }

public:
    vector<vector<int>> criticalConnections(
        int n, vector<vector<int>>& connections) {
        vector<vector<int>> adj(n);
        for (const vector<int>& e : connections) {
            int u = e[0];
            int v = e[1];
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        time = 0;
        dt.assign(n, -1);
        low.assign(n, 0);

        vector<vector<int>> cc;
        for (int u = 0; u < n; u++) {
            if (dt[u] == -1) {
                dfs(u, -1, adj, cc);
            }
        }
        return cc;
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
