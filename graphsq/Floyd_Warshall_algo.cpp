#include <algorithm>
#include <iostream>
#include <limits>
#include <vector>

using namespace std;

class FloydWarshall {
public:
    using DistanceMatrix = vector<vector<long long>>;

    explicit FloydWarshall(int vertexCount)
        : distances(vertexCount, vector<long long>(vertexCount, INF)) {
        for (int vertex = 0; vertex < vertexCount; ++vertex) {
            distances[vertex][vertex] = 0;
        }
    }

    void addEdge(int from, int to, long long weight) {
        long long& currentWeight = distances.at(from).at(to);
        if (weight < currentWeight) {
            currentWeight = weight;
        }
    }

    DistanceMatrix shortestDistances() const {
        DistanceMatrix result = distances;

        for (size_t intermediate = 0; intermediate < result.size(); ++intermediate) {
            for (size_t from = 0; from < result.size(); ++from) {
                if (result[from][intermediate] == INF) {
                    continue;
                }

                for (size_t to = 0; to < result.size(); ++to) {
                    if (result[intermediate][to] == INF) {
                        continue;
                    }

                    const long long left = result[from][intermediate];
                    const long long right = result[intermediate][to];
                    if ((right > 0 && left > numeric_limits<long long>::max() - right) ||
                        (right < 0 && left < numeric_limits<long long>::min() - right)) {
                        continue;
                    }

                    result[from][to] = min(result[from][to], left + right);
                }
            }
        }

        return result;
    }

    bool hasNegativeCycle(const DistanceMatrix& result) const {
        for (size_t vertex = 0; vertex < result.size(); ++vertex) {
            if (result[vertex][vertex] < 0) {
                return true;
            }
        }
        return false;
    }

    void printDistances(const DistanceMatrix& result) const {
        cout << "All-pairs shortest distances:\n";
        for (const vector<long long>& row : result) {
            for (long long distance : row) {
                if (distance == INF) {
                    cout << "INF ";
                } else {
                    cout << distance << ' ';
                }
            }
            cout << '\n';
        }
    }

private:
    static constexpr long long INF = numeric_limits<long long>::max();
    DistanceMatrix distances;
};

constexpr long long FloydWarshall::INF;

int main() {
    FloydWarshall graph(4);

    graph.addEdge(0, 1, 5);
    graph.addEdge(0, 3, 10);
    graph.addEdge(1, 2, 3);
    graph.addEdge(2, 3, 1);

    const FloydWarshall::DistanceMatrix distances = graph.shortestDistances();
    graph.printDistances(distances);

    if (graph.hasNegativeCycle(distances)) {
        cout << "Graph contains a negative-weight cycle.\n";
    }

    return 0;
}