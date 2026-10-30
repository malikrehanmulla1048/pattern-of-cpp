#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class Graph {
private:
    vector<vector<pair<int, int>>> adj;
    vector<int> discoveryTime;
    vector<int> low;
    vector<bool> isArticulationPoint;
    int timer = 0;

    void dfs(int vertex, int parentEdge) {
        discoveryTime[vertex] = low[vertex] = timer++;
        int children = 0;

        for (const auto& edge : adj[vertex]) {
            int neighbor = edge.first;
            int edgeId = edge.second;

            if (edgeId == parentEdge) {
                continue;
            }

            if (discoveryTime[neighbor] == -1) {
                ++children;
                dfs(neighbor, edgeId);
                low[vertex] = min(low[vertex], low[neighbor]);

                if (parentEdge != -1 && low[neighbor] >= discoveryTime[vertex]) {
                    isArticulationPoint[vertex] = true;
                }
            } else {
                low[vertex] = min(low[vertex], discoveryTime[neighbor]);
            }
        }

        if (parentEdge == -1 && children > 1) {
            isArticulationPoint[vertex] = true;
        }
    }

public:
    explicit Graph(int vertexCount) : adj(vertexCount + 1) {}

    void addEdge(int u, int v, int edgeId) {
        adj[u].push_back({v, edgeId});
        adj[v].push_back({u, edgeId});
    }

    vector<int> findArticulationPoints() {
        int vertexCount = static_cast<int>(adj.size()) - 1;
        discoveryTime.assign(vertexCount + 1, -1);
        low.assign(vertexCount + 1, -1);
        isArticulationPoint.assign(vertexCount + 1, false);
        timer = 0;

        for (int vertex = 1; vertex <= vertexCount; ++vertex) {
            if (discoveryTime[vertex] == -1) {
                dfs(vertex, -1);
            }
        }

        vector<int> result;
        for (int vertex = 1; vertex <= vertexCount; ++vertex) {
            if (isArticulationPoint[vertex]) {
                result.push_back(vertex);
            }
        }
        return result;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int vertexCount, edgeCount;
    cin >> vertexCount >> edgeCount;

    Graph graph(vertexCount);
    for (int edgeId = 0; edgeId < edgeCount; ++edgeId) {
        int u, v;
        cin >> u >> v;
        graph.addEdge(u, v, edgeId);
    }

    vector<int> articulationPoints = graph.findArticulationPoints();
    cout << articulationPoints.size() << '\n';
    for (int vertex : articulationPoints) {
        cout << vertex << ' ';
    }
    cout << '\n';

    return 0;
}