#include <iostream>
#include <vector>
#include <limits>

using namespace std;

struct Edge {
    int from;
    int to;
    long long weight;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int vertexCount, edgeCount;
    cin >> vertexCount >> edgeCount;

    vector<Edge> edges(edgeCount);
    for (Edge& edge : edges) {
        cin >> edge.from >> edge.to >> edge.weight;
    }

    int source;
    cin >> source;

    const long long INF = numeric_limits<long long>::max();
    vector<long long> distance(vertexCount, INF);
    distance[source] = 0;

    for (int i = 0; i < vertexCount - 1; ++i) {
        bool updated = false;
        for (const Edge& edge : edges) {
            if (distance[edge.from] != INF &&
                distance[edge.from] + edge.weight < distance[edge.to]) {
                distance[edge.to] = distance[edge.from] + edge.weight;
                updated = true;
            }
        }
        if (!updated) {
            break;
        }
    }

    for (const Edge& edge : edges) {
        if (distance[edge.from] != INF &&
            distance[edge.from] + edge.weight < distance[edge.to]) {
            cout << "Negative-weight cycle is reachable from the source.\n";
            return 0;
        }
    }

    for (int vertex = 0; vertex < vertexCount; ++vertex) {
        cout << "Distance from " << source << " to " << vertex << " = ";
        if (distance[vertex] == INF) {
            cout << "INF\n";
        } else {
            cout << distance[vertex] << '\n';
        }
    }

    return 0;
}