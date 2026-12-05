#include<iostream>
#include<vector>
#include<set>
using namespace std;

class graph{
    public:
    vector<vector<int>> adj;
    int v;

    int time;
    vector<int> dt,low;

    graph(int v){
        this->v = v;
        adj.resize(v);
    }

    void addedge(int u ,int v){
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void dfs(int u ,int parU,set<int>&cp){
        dt[u] = low[u] = ++time;
        int children = 0;

        for(int i = 0 ;i < adj[u].size();i++){
            int v = adj[u][i];

            if(dt[v] == -1){
                children++;
                dfs(v,u,cp);
                low[u] = min(low[u],low[v]);

                if(parU != -1 && low[v] >= dt[u]){
                    cp.insert(u);
                }
            }
            else if(v != parU){
                low[u] = min(low[u],dt[v]);
            }
        }
        if(parU == -1 && children > 1){
            cp.insert(u);
        }
    }

    int articulationpoints(){
        time = 0;
        dt.resize(v,-1);
        low.resize(v);

        set<int> criticalpoints;

        for(int i = 0;i < v ; i++){
            if(dt[i] == -1){
                dfs(i,-1,criticalpoints);
            }
        }

        for(auto val: criticalpoints){
            cout << val << " ";
        }
        cout << endl; 

        return criticalpoints.size();
    }
};

int main(){
    graph g(6);

    g.addedge(1,0);
    g.addedge(1,2);
    g.addedge(4,3);
    g.addedge(4,5);
    g.addedge(4,1);

    cout << g.articulationpoints() << endl;

    return 0;
}