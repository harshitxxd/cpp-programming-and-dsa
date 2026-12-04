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

    void fillOrder(int node, vector<bool>& visited, stack<int>& order) {
        visited[node] = true;
        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                fillOrder(neighbor, visited, order);
            }
        }
        order.push(node);
    }

    void dfs(int node, const vector<vector<int>>& graph, vector<bool>& visited) {
        visited[node] = true;
        cout << node << " ";
        for (int neighbor : graph[node]) {
            if (!visited[neighbor]) {
                dfs(neighbor, graph, visited);
            }
        }
    }

    void kosaraju() {
        vector<bool> visited(V, false);
        stack<int> order;

        for (int node = 0; node < V; node++) {
            if (!visited[node]) {
                fillOrder(node, visited, order);
            }
        }

        vector<vector<int>> transpose(V);
        for (int node = 0; node < V; node++) {
            for (int neighbor : adj[node]) {
                transpose[neighbor].push_back(node);
            }
        }

        fill(visited.begin(), visited.end(), false);
        cout << "Strongly connected components:" << endl;

        while (!order.empty()) {
            int node = order.top();
            order.pop();
            if (!visited[node]) {
                dfs(node, transpose, visited);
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