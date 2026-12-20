/*
 * Problem 04: Bellman-Ford Algorithm
 *
 * Given a directed weighted graph, calculate
 * the shortest distances from a source vertex.
 *
 * The graph may contain negative edge weights.
 * Detect any negative weight cycle reachable
 * from the source and display a warning instead
 * of the shortest distances.
 */

#include <iostream>
#include <vector>
#include <climits>
using namespace std;

struct Edge
{
    int u;
    int v;
    int weight;
};

void bellmanFord(const vector<Edge>& edges,
                 int V, int source)
{
    vector<long long> dist(V, LLONG_MAX);

    dist[source] = 0;

    for (int i = 0; i < V - 1; i++)
    {
        bool updated = false;

        for (const Edge& edge : edges)
        {
            int u = edge.u;
            int v = edge.v;
            int w = edge.weight;

            if (dist[u] != LLONG_MAX &&
                dist[u] + w < dist[v])
            {
                dist[v] = dist[u] + w;
                updated = true;
            }
        }

        if (!updated)
            break;
    }

    // Detect negative weight cycles.

    for (const Edge& edge : edges)
    {
        if (dist[edge.u] != LLONG_MAX &&
            dist[edge.u] + edge.weight < dist[edge.v])
        {
            cout << "Negative weight cycle detected!"
                 << endl;
            return;
        }
    }

    cout << "Shortest distances from source "
         << source << ":" << endl;

    for (int v = 0; v < V; v++)
    {
        cout << source << " to " << v << " = ";

        if (dist[v] == LLONG_MAX)
            cout << "Unreachable";
        else
            cout << dist[v];

        cout << endl;
    }
}

int main()
{
    int V, E;
    cin >> V >> E;

    if (V <= 0 || E < 0)
        return 0;

    vector<Edge> edges(E);

    for (int i = 0; i < E; i++)
    {
        cin >> edges[i].u
            >> edges[i].v
            >> edges[i].weight;
    }

    int source;
    cin >> source;

    bellmanFord(edges, V, source);

    return 0;
}