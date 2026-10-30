#include<iostream>
#include<vector>
#include<climits>
using namespace std;
class DisjointSet{
    int V;
    vector<int> parent,rank;
public:
    DisjointSet(int V){
        this->V = V;
        for(int i=0;i<V;i++){
            parent.push_back(i);
            rank.push_back(0);
        }
    }

    void Union(int u,int v)
    {
        int p1 = find(u);
        int p2 = find(v);
        if(rank[p1] == rank[p2]) 
        {
            parent[p2] = parent[p1];
            rank[p1] ++;
        }
        else if(rank[p1] > rank[p2])
        {
            parent[p2] = parent[p1];
        }
        else{
            parent[p1] = parent[p2];
        }

    }
    int find(int u){
        if(parent[u]==u) return u;
        return find(parent[u]);
    }
    void display(){
        for(int i=0;i<V;i++)
        {
            cout<<parent[i]<<" ";

        }
        cout<<endl;
        for(int i=0;i<V;i++){
            cout<<rank[i]<<" ";
        }
        cout<<endl;
    }
};
int main(){
    DisjointSet dsu(6);
    dsu.Union(0,1);
    // dsu.Union(0,3);
    dsu.Union(2,3);
    cout<<dsu.find(3)<<endl;
    dsu.Union(0,3);
    dsu.Union(0,4);
    dsu.Union(0,5);
    dsu.display();
}