/*
 * File: strongly_connected_graph.cpp
 * Description: Finds the strongly connected components of a directed graph
 *              using Kosaraju's algorithm.
 *
 * Time Complexity: O(V + E) - each vertex and edge is visited a constant number
 *                  of times.
 * Space Complexity: O(V + E) - adjacency lists, visited array, and DFS stack.
 *
 */

#include <algorithm>
#include <iostream>
#include <stack>
#include <vector>
using namespace std;

class Graph {
public:
    vector<vector<int>> adj;
    int V;

    Graph(int V) {
        this->V = V;
        adj.resize(V);
    }

    void addEdge(int u, int v) {
        adj[u].push_back(v);
    }

    void toposort(int curr, vector<bool>& vis, stack<int>& s) {
        vis[curr] = true;
        for (int neighbor : adj[curr]) {
            if (!vis[neighbor]) {
                toposort(neighbor, vis, s);
            }
        }
        s.push(curr);
    }

    void dfs(int curr, const vector<vector<int>>& transpose, vector<bool>& vis) {
        vis[curr] = true;
        cout << curr << " ";
        for (int neighbor : transpose[curr]) {
            if (!vis[neighbor]) {
                dfs(neighbor, transpose, vis);
            }
        }
    }

    void kosaraju() {
        vector<bool> vis(V, false);
        stack<int> s;

        for (int curr = 0; curr < V; curr++) {
            if (!vis[curr]) {
                toposort(curr, vis, s);
            }
        }

        vector<vector<int>> transpose(V);
        for (int u = 0; u < V; u++) {
            for (int v : adj[u]) {
                transpose[v].push_back(u);
            }
        }

        fill(vis.begin(), vis.end(), false);
        cout << "Strongly connected components:" << endl;

        while (!s.empty()) {
            int curr = s.top();
            s.pop();
            if (!vis[curr]) {
                dfs(curr, transpose, vis);
                cout << endl;
            }
        }
    }
};

int main() {
    Graph graph(5);

    graph.addEdge(0, 2);
    graph.addEdge(0, 3);
    graph.addEdge(1, 0);
    graph.addEdge(2, 1);
    graph.addEdge(3, 4);

    graph.kosaraju();
    return 0;
}