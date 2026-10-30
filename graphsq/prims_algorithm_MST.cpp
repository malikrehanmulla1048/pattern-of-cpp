#include <iostream>
#include <functional>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

struct Edge {
    int to;
    long long weight;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int vertexCount, edgeCount;
    cin >> vertexCount >> edgeCount;

    vector<vector<Edge>> adj(vertexCount);
    for (int i = 0; i < edgeCount; ++i) {
        int from, to;
        long long weight;
        cin >> from >> to >> weight;
        adj[from].push_back({to, weight});
        adj[to].push_back({from, weight});
    }

    if (vertexCount == 0) {
        cout << "MST weight: 0\n";
        return 0;
    }

    vector<bool> visited(vertexCount, false);
    vector<pair<int, int>> mstEdges;
    long long totalWeight = 0;
    priority_queue<
        pair<long long, pair<int, int>>,
        vector<pair<long long, pair<int, int>>>,
        greater<pair<long long, pair<int, int>>>> minHeap;

    minHeap.push(make_pair(0LL, make_pair(0, -1)));

    while (!minHeap.empty()) {
        pair<long long, pair<int, int>> current = minHeap.top();
        minHeap.pop();
        long long weight = current.first;
        int vertex = current.second.first;
        int parent = current.second.second;

        if (visited[vertex]) {
            continue;
        }

        visited[vertex] = true;
        totalWeight += weight;
        if (parent != -1) {
            mstEdges.push_back(make_pair(parent, vertex));
        }

        for (const Edge& edge : adj[vertex]) {
            if (!visited[edge.to]) {
                minHeap.push(make_pair(edge.weight, make_pair(edge.to, vertex)));
            }
        }
    }

    if (static_cast<int>(mstEdges.size()) != vertexCount - 1) {
        cout << "MST does not exist; the graph is disconnected.\n";
        return 0;
    }

    cout << "MST weight: " << totalWeight << '\n';
    cout << "Edges in the MST:\n";
    for (const auto& edge : mstEdges) {
        cout << edge.first << " -- " << edge.second << '\n';
    }

    return 0;
}