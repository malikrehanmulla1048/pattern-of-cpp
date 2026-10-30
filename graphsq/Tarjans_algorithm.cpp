#include <iostream>
#include <algorithm>
#include <vector>
#include <stack>

using namespace std;

class Graph {
private:
    vector<vector<int>> adj;
    vector<int> discoveryTime;
    vector<int> low;
    vector<bool> onStack;
    stack<int> active;
    int timer = 0;
    vector<vector<int>> components;

    void dfs(int vertex) {
        discoveryTime[vertex] = low[vertex] = timer++;
        active.push(vertex);
        onStack[vertex] = true;

        for (int neighbor : adj[vertex]) {
            if (discoveryTime[neighbor] == -1) {
                dfs(neighbor);
                low[vertex] = min(low[vertex], low[neighbor]);
            } else if (onStack[neighbor]) {
                low[vertex] = min(low[vertex], discoveryTime[neighbor]);
            }
        }

        if (low[vertex] == discoveryTime[vertex]) {
            components.emplace_back();
            while (true) {
                int member = active.top();
                active.pop();
                onStack[member] = false;
                components.back().push_back(member);
                if (member == vertex) {
                    break;
                }
            }
        }
    }

public:
    explicit Graph(int vertexCount) : adj(vertexCount) {}

    void addEdge(int from, int to) {
        adj[from].push_back(to);
    }

    vector<vector<int>> findStronglyConnectedComponents() {
        int vertexCount = static_cast<int>(adj.size());
        discoveryTime.assign(vertexCount, -1);
        low.assign(vertexCount, -1);
        onStack.assign(vertexCount, false);
        timer = 0;
        components.clear();

        for (int vertex = 0; vertex < vertexCount; ++vertex) {
            if (discoveryTime[vertex] == -1) {
                dfs(vertex);
            }
        }

        return components;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int vertexCount, edgeCount;
    cin >> vertexCount >> edgeCount;

    Graph graph(vertexCount);
    for (int i = 0; i < edgeCount; ++i) {
        int from, to;
        cin >> from >> to;
        graph.addEdge(from, to);
    }

    vector<vector<int>> components = graph.findStronglyConnectedComponents();

    cout << components.size() << '\n';
    for (const vector<int>& component : components) {
        for (int vertex : component) {
            cout << vertex << ' ';
        }
        cout << '\n';
    }

    return 0;
}