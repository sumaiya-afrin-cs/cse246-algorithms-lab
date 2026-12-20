/*
 * Problem 02: Dijkstra's Algorithm
 *
 * Given a weighted graph with non-negative edge
 * weights, find the shortest path from a source
 * vertex to every other vertex.
 *
 * Use a parent array to reconstruct each path.
 * Display the shortest paths and their costs.
 */

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <functional>
#include <climits>
using namespace std;

void dijkstra(const vector<vector<pair<int, int>>>& graph,
              int V, int source)
{
    vector<long long> dist(V, LLONG_MAX);
    vector<int> parent(V, -1);

    priority_queue<
        pair<long long, int>,
        vector<pair<long long, int>>,
        greater<pair<long long, int>>
    > pq;

    dist[source] = 0;
    pq.push({0, source});

    while (!pq.empty())
    {
        long long currentDist = pq.top().first;
        int u = pq.top().second;

        pq.pop();

        if (currentDist != dist[u])
            continue;

        for (const auto& edge : graph[u])
        {
            int v = edge.first;
            int weight = edge.second;

            if (dist[u] + weight < dist[v])
            {
                dist[v] = dist[u] + weight;
                parent[v] = u;

                pq.push({dist[v], v});
            }
        }
    }

    for (int v = 0; v < V; v++)
    {
        if (v == source)
            continue;

        cout << "Path " << source << " to "
             << v << ": ";

        if (dist[v] == LLONG_MAX)
        {
            cout << "Unreachable" << endl;
            continue;
        }

        vector<int> path;

        for (int u = v; u != -1; u = parent[u])
            path.push_back(u);

        reverse(path.begin(), path.end());

        for (int i = 0; i < path.size(); i++)
        {
            if (i > 0)
                cout << " -> ";

            cout << path[i];
        }

        cout << " (cost " << dist[v] << ")" << endl;
    }
}

int main()
{
    int V, E, directed;
    cin >> V >> E >> directed;

    if (V <= 0 || E < 0)
        return 0;

    vector<vector<pair<int, int>>> graph(V);

    for (int i = 0; i < E; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;

        if (w < 0)
        {
            cout << "Negative edge weights are not allowed."
                 << endl;
            return 0;
        }

        graph[u].push_back({v, w});

        if (directed == 0)
            graph[v].push_back({u, w});
    }

    int source;
    cin >> source;

    dijkstra(graph, V, source);

    return 0;
}