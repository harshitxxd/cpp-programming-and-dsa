/*
 * File: prim_alogrithm.cpp
 * Description: Computes the minimum spanning tree (MST) cost of a weighted
 *              undirected graph using Prim's algorithm and a min-heap.
 *
 * Time Complexity: O((V + E) log V) - priority queue operations over edges.
 * Space Complexity: O(V + E) - adjacency list, MST visited array, and min-heap.
 *
 */

#include<iostream>
#include<vector>
#include<list>
#include<queue>
using namespace std;

int printMST(int v,vector<vector<pair<int,int>>>adj){
    vector<bool>inMST(v,false);
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>> >pq;
    int mstcost = 0;

    pq.push({0,0});

    while(pq.size() > 0){
        auto p = pq.top();
        int wt = p.first;
        int u = p.second;
        pq.pop();

        if(!inMST[u]){
            inMST[u] = true;
            mstcost += wt;

            for(int i = 0; i < adj[u].size();i++){
                int v = adj[u][i].first;
                int w = adj[u][i].second;
                if(!inMST[v]){
                    pq.push({w,v});
                }
            }
        }
    }

    return mstcost;
}

int main(){
    int v = 4;
    vector<vector<pair<int,int>>>adj(v);

    adj[0].push_back({1,10});
    adj[1].push_back({0,10});

    adj[0].push_back({3,30});
    adj[3].push_back({0,30});

    adj[0].push_back({2,15});
    adj[2].push_back({0,15});

    adj[1].push_back({3,40});
    adj[3].push_back({1,40});

    adj[2].push_back({3,50});
    adj[3].push_back({2,50});

    cout << "minimum cost of MST = " << printMST(v,adj) << endl;
    return 0;
}
