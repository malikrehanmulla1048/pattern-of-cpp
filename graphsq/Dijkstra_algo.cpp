#include<iostream>
#include<vector>
#include<stack>
#include<queue>
#include<limits>
#include<climits>
using namespace std;
class Edge{
public:
    int v;
    int wht;

    Edge(int v, int wht)
    {
        this->wht = wht;
        this->v = v;
    }
};
void bellmanFord(int src, int V, const vector<vector<Edge>>& g)
{
    vector<int> dis(V, INT_MAX);
    dis[src] = 0;

    for (int i = 0; i < V - 1; i++)
    {
        bool updated = false;

        for (int u = 0; u < V; u++)
        {
            if (dis[u] == INT_MAX)
                continue;

            for (const Edge& e : g[u])
            {
                if (dis[e.v] > dis[u] + e.wht)
                {
                    dis[e.v] = dis[u] + e.wht;
                    updated = true;
                }
            }
        }

        if (!updated)
            break;
    }

    for (int u = 0; u < V; u++)
    {
        if (dis[u] == INT_MAX)
            continue;

        for (const Edge& e : g[u])
        {
            if (dis[e.v] > dis[u] + e.wht)
            {
                cout << "Graph contains a negative weight cycle." << endl;
                return;
            }
        }
    }

    cout << "Bellman-Ford distances from " << src << ":" << endl;
    for (int i = 0; i < V; ++i)
    {
        if (dis[i] == INT_MAX)
            cout << "Distance from " << src << " to " << i << " = INF" << endl;
        else
            cout << "Distance from " << src << " to " << i << " = " << dis[i] << endl;
    }
}

void dijkstra(int src, int V, const vector<vector<Edge>>& g)
{
    vector<int> dis(V, INT_MAX);
    // for creating a min heap
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

    dis[src] = 0;
    pq.push({dis[src], src});

    while(!pq.empty())
    {
        int u = pq.top().second;
        int dist = pq.top().first;
        pq.pop();

        if(dist != dis[u])
            continue;

        for(const Edge& vi : g[u])
        {
            if(dis[vi.v] > dis[u] + vi.wht)
            {
                dis[vi.v] = dis[u] + vi.wht;
                pq.push({dis[vi.v], vi.v});
            }
        }
    }

    for(int i = 0; i < V; ++i)
    {
        cout << "Distance from " << src << " to " << i << " = " << dis[i] << endl;
    }
}

int main()
{
    int V = 6;
    vector<vector<Edge>> g(V);
    //edge(vertex , weight)
    //0--2-->1
    g[0].push_back(Edge(1,2));
    //0--4-->2
    g[0].push_back(Edge(2,4));
    // 1--7-->3
    g[1].push_back(Edge(3,7));
    // 1--1-->2
    g[1].push_back(Edge(2,1));
    // 2--3-->4
    g[2].push_back(Edge(4,3));
    // 4--2-->3
    g[4].push_back(Edge(3,2));
    // 4--5-->5
    g[4].push_back(Edge(5,5));
    // 3--1-->5
    g[3].push_back(Edge(5,1));

    bellmanFord(0, V, g);
    cout << "\n";
    dijkstra(0, V, g);
    return 0;
}