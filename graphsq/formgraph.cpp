#include <iostream>
#include <vector>
#include <string>
#include <list>
#include <stack>
#include <queue>
using namespace std;

class Graph{
    int V;
    list<int> *l;
public:
    Graph(int V){
        this->V = V;
        l = new list<int> [V];
    }
    void addEdge(int i,int j,bool undir = true){
        l[i].push_back(j);
        if(undir){
            l[j].push_back(i);
        }
    }
    void printAdjList(){
        for(int i=0;i<V;i++){
            cout<<i<<"->";
            for(auto node:l[i]){
                cout<<node<<",";
            }
            cout<<endl;
        }
    }
    void breadthFirstSearch(int source){
        vector<bool> visited(V,false);
        queue<int> q;
        visited[source] = true;
        q.push(source);

        while(!q.empty()){
            int f = q.front();
            cout<<f<<endl;
            q.pop();
            for(auto nbr:l[f]){
                if(!visited[nbr]){
                    q.push(nbr);
                    visited[nbr] = true;
                }
            }
        }
    }
    void topologicalSort(){
        vector<bool> visited(V,false);
        stack<int> s;
        for(int i=0;i<V;i++){
            if(!visited[i]){
                topoHelper(i,visited,s);
            }
        }
        while(!s.empty()){
            cout<<s.top()<<endl;
            s.pop();
        }
    }
    //KHANS ALGORITHM
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> adj(numCourses);
        vector<int> inDegree(numCourses, 0);

        // 1. Build the adjacency list and compute in-degrees
        // Edge: [a, b] means b -> a (must take course b before course a)
        for (const auto& edge : prerequisites) {
            int dest = edge[0];
            int src = edge[1];
            adj[src].push_back(dest);
            inDegree[dest]++;
        }

        // 2. Push all nodes with 0 in-degree into the queue
        queue<int> q;
        for (int i = 0; i < numCourses; ++i) {
            if (inDegree[i] == 0) {
                q.push(i);
            }
        }

        // 3. Process the queue (BFS)
        vector<int> order;
        while (!q.empty()) {
            int node = q.front();
            q.pop();
            order.push_back(node);

            // Reduce in-degree of all adjacent nodes
            for (int neighbor : adj[node]) {
                inDegree[neighbor]--;
                if (inDegree[neighbor] == 0) {
                    q.push(neighbor);
                }
            }
        }

        // 4. Cycle detection check
        // If order doesn't contain all nodes, there is a cycle (graph is not a DAG)
        if (order.size() != numCourses) {
            return {};
        }

        return order;
    }
     
private:
    void topoHelper(int source, vector<bool> &visited, stack<int> &s){
        visited[source] = true;
        for(auto nbr:l[source]){
            if(!visited[nbr]){
                topoHelper(nbr,visited,s);
            }
        }
        s.push(source);
    }
    bool findCircleDirectional(int source, vector<bool> &visited, vector<bool> &stack){
        visited[source] = true;
        stack[source] = true;
        for(auto nbr:l[source])
        {
            if(stack[nbr]){
                cout<<"Cycle is present"<<endl;
                return true;
            }
            else if(!visited[nbr])
            {
                if(findCircleDirectional(nbr,visited,stack)){
                    return true;
                }
            }
            
        }
        stack[source] = false;
        return false;
    }
    void depthFirstSearchHelper(int source ,vector<bool> &visited){
        cout<<source<<endl;
        visited[source] = true;
        for(auto nbr: l[source])
        {
            if(!visited[nbr]){
                depthFirstSearchHelper(nbr,visited);
            }
        }
    }
    bool isCyclicHelper(int source, vector<bool> &visited){
        queue<pair<int,int>> q;
        visited[source] = true;
        q.push({source,-1});
        while(!q.empty()){
            int u = q.front().first;
            int parent = q.front().second;
            q.pop();
            for(auto v:l[u]){
                if(!visited[v]){
                    visited[v] = true;
                    q.push({v,u});
                }
                else if(v != parent){
                    return true;
                }
            }
        }
        return false;
    }
public:
    void depthFirstSearch(int source){
        vector<bool> visited(V,false);
        depthFirstSearchHelper(source,visited);
    }
    bool isCyclic(){
        vector<bool> visited(V,false);
        for(int i=0;i<V;i++){
            if(!visited[i]){
                if(isCyclicHelper(i,visited)){
                    return true;
                }
            }
        }
        return false;
    }
};
int main(){
    Graph g(7);
    g.addEdge(0,1);
    g.addEdge(1,2);
    g.addEdge(2,3);
    g.addEdge(3,4);
    g.addEdge(4,5);
    g.addEdge(5,6);
    g.addEdge(6,0);
    g.addEdge(3,0);
    g.printAdjList();
    // g.breadthFirstSearch(0);
    g.depthFirstSearch(0);
    return 0;
}