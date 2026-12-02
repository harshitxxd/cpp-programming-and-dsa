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
    int t;
    vector<int> dt;
    vector<int> low;

    void dfs(int u, int par, const vector<vector<int>>& adj,
             vector<vector<int>>& br) {
        dt[u] = low[u] = ++t;

        for (int v : adj[u]) {
            if (dt[v] == -1) {
                dfs(v, u, adj, br);
                low[u] = min(low[u], low[v]);

                if (low[v] > dt[u]) {
                    br.push_back({u, v});
                }
            } else if (v != par) {
                low[u] = min(low[u], dt[v]);
            }
        }
    }

public:
    vector<vector<int>> criticalConnections(
        int n, vector<vector<int>>& con) {
        vector<vector<int>> adj(n);
        for (const vector<int>& e : con) {
            int u = e[0];
            int v = e[1];
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        t = 0;
        dt.assign(n, -1);
        low.assign(n, 0);

        vector<vector<int>> br;
        for (int u = 0; u < n; u++) {
            if (dt[u] == -1) {
                dfs(u, -1, adj, br);
            }
        }
        return br;
    }
};

int main() {
    Solution s;

    vector<vector<int>> con1 = {
        {0, 1}, {1, 2}, {2, 0}, {1, 3}
    };
    vector<vector<int>> br1 = s.criticalConnections(4, con1);
    cout << "Example 1:";
    for (const vector<int>& e : br1) {
        cout << " [" << e[0] << ',' << e[1] << ']';
    }
    cout << '\n';

    vector<vector<int>> con2 = {{0, 1}};
    vector<vector<int>> br2 = s.criticalConnections(2, con2);
    cout << "Example 2:";
    for (const vector<int>& e : br2) {
        cout << " [" << e[0] << ',' << e[1] << ']';
    }
    cout << '\n';

    return 0;
}
