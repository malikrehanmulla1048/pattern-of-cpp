#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

using namespace std;

struct Edge {
    int from;
    int to;
    long long weight;
};

class DisjointSet {
private:
    vector<int> parent;
    vector<int> rank;

public:
    explicit DisjointSet(int size) : parent(size), rank(size, 0) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int vertex) {
        if (parent[vertex] != vertex) {
            parent[vertex] = find(parent[vertex]);
        }
        return parent[vertex];
    }

    bool unite(int first, int second) {
        int rootFirst = find(first);
        int rootSecond = find(second);
        if (rootFirst == rootSecond) {
            return false;
        }

        if (rank[rootFirst] < rank[rootSecond]) {
            swap(rootFirst, rootSecond);
        }
        parent[rootSecond] = rootFirst;
        if (rank[rootFirst] == rank[rootSecond]) {
            ++rank[rootFirst];
        }
        return true;
    }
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

    sort(edges.begin(), edges.end(), [](const Edge& first, const Edge& second) {
        return first.weight < second.weight;
    });

    DisjointSet dsu(vertexCount);
    vector<Edge> mst;
    long long totalWeight = 0;

    for (const Edge& edge : edges) {
        if (dsu.unite(edge.from, edge.to)) {
            mst.push_back(edge);
            totalWeight += edge.weight;
        }
    }

    if (static_cast<int>(mst.size()) != vertexCount - 1) {
        cout << "MST does not exist; the graph is disconnected.\n";
        return 0;
    }

    cout << "MST weight: " << totalWeight << '\n';
    cout << "Edges in the MST:\n";
    for (const Edge& edge : mst) {
        cout << edge.from << " -- " << edge.to << " : " << edge.weight << '\n';
    }

    return 0;
}