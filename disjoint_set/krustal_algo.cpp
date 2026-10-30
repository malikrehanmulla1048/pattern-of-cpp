#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
class Edge{
public:
    int src,dest,weight;

    Edge(int src,int dest,int weight){
        this->src = src;
        this->dest = dest;
        this->weight = weight;
    }
    bool operator<(const Edge &e) const{
        return weight < e.weight;
    }
};

class Graph{
public:
    int V;
    vector<int> parent,rank;
    vector<Edge> edges;
    Graph(int V){
        this->V = V;
        parent.resize(V);
        rank.resize(V,0);
        for(int i=0;i<V;i++) parent[i] = i;
    }

    void addEdge(int a,int b ,int wht){
        edges.push_back(Edge(a,b,wht));
    }

    int find(int u){
        if(parent[u]==u) return u;
        return parent[u] = find(parent[u]);
    }

    void Union(int u,int v){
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

    void kruskalMST(){
        sort(edges.begin(),edges.end());
        vector<Edge> mst;
        for(auto e: edges){
            int u = e.src;
            int v = e.dest;
            if(find(u) != find(v)){
                mst.push_back(e);
                Union(u,v);
            }
        }
        cout<<"Edges in the Minimum Spanning Tree:\n";
        for(auto e: mst){
            cout<<e.src<<" -- "<<e.dest<<" == "<<e.weight<<"\n";
        }
    }
};
    