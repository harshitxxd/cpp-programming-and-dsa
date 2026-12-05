#include<iostream>
#include<vector>
using namespace std;

class graph{
    public:
    vector<vector<pair<int,int> >> adj;
    int v;
    graph(int v){
        this->v = v;
        adj.resize(v);
    }

    void addedge(int u,int v,int wt){
            adj[u].push_back({v,wt});
    }

    void floydwarshall(){
        const int INF = 1e9;

        vector<vector<int>> dist(v,vector<int>(v,INF));

        for(int i = 0;i < v;i++){
            dist[i][i] = 0;
        }

        for(int u = 0;u < v;u++){
            for(auto edge: adj[u]){
                int v = edge.first;
                int wt = edge.second;
                dist[u][v]= wt;
            }
        }

        for (int k =0 ;k < v;k++){
            for(int i = 0 ; i < v;i++){
                for(int j = 0; j <v;j++){
                    dist[i][j]= min(dist[i][j],dist[i][k]+dist[k][j]);
                }
            }
        }

        for(int i = 0;i <v;i++){
            for(int j =0;j < v;j++){
                if(dist[i][j] == INF){
                    cout << "INF ";
                }else{
                    cout <<dist[i][j]<< " ";
                }
            }
            cout << endl;
        }
        for(int i = 0 ;i < v;i++){
            if(dist[i][i] < 0){
                cout << "negative weighted cycle exist \n";
                break;
            }
        }
    }
};

int main(){
    graph g(4);

    g.addedge(0,1,4);
    g.addedge(0,2,11);
    g.addedge(1,2,2);
    g.addedge(1,3,8);
    g.addedge(2,3,3);

    g.floydwarshall();

    return 0;
}