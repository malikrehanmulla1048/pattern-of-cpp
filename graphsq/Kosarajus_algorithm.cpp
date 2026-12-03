#include <iostream>
#include <vector>
#include <stack>

using namespace std;

class Graph {
private:
    int V; // Number of vertices
    vector<vector<int>> adj;

    // Helper function for topological sort
    void topSort(int curr, vector<bool>& visited, stack<int>& s) {
        visited[curr] = true;

        for (int v : adj[curr]) {
            if (!visited[v]) {
                topSort(v, visited, s);
            }
        }
        s.push(curr);
    }

    // Helper function for DFS on the transpose graph
    void dfs(int curr, vector<bool>& visited, const vector<vector<int>>& transposeGraph) {
        visited[curr] = true;
        cout << curr << " ";

        for (int v : transposeGraph[curr]) {
            if (!visited[v]) {
                dfs(v, visited, transposeGraph);
            }
        }
    }

public:
    Graph(int V) {
        this->V = V;
        adj.resize(V);
    }

    void addEdge(int u, int v) {
        adj[u].push_back(v); // Directed edge from u to v
    }

    // Function to find Strongly Connected Components (SCCs) using Kosaraju's Algorithm
    void kosarajuSCC() {
        stack<int> s;
        vector<bool> visited(V, false);

        // Step 1: Store vertices in topological order using a stack
        for (int i = 0; i < V; i++) {
            if (!visited[i]) {
                topSort(i, visited, s);
            }
        }

        // Step 2: Create the transpose graph (reverse all edges)
        vector<vector<int>> transposeGraph(V);
        for (int u = 0; u < V; u++) {
            for (int v : adj[u]) {
                transposeGraph[v].push_back(u);
            }
        }

        // Reset visited array for the DFS on the transpose graph
        fill(visited.begin(), visited.end(), false);

        // Step 3: Perform DFS on the transpose graph in the order defined by the stack
        cout << "Strongly Connected Components:\n";
        while (!s.empty()) {
            int curr = s.top();
            s.pop();

            if (!visited[curr]) {
                dfs(curr, visited, transposeGraph);
                cout << endl;
            }
        }
    }
};

int main() {
    // Creating a sample directed graph
    Graph g(5);
    g.addEdge(0, 2);
    g.addEdge(0, 3);
    g.addEdge(1, 0);
    g.addEdge(2, 1);
    g.addEdge(3, 4);

    g.kosarajuSCC();

    return 0;
}

