/*
 * Problem 01: Prim's Algorithm
 *
 * A university wants to connect its campus buildings
 * using fibre-optic cables at minimum total cost.
 *
 * Implement Prim's algorithm using an adjacency
 * matrix, starting from vertex 0.
 *
 * Display the selected edges in their selection
 * order and the total cost of the MST.
 */

#include <iostream>
#include <vector>
#include <climits>
using namespace std;

void primMST(const vector<vector<int>>& graph, int V)
{
    vector<int> key(V, INT_MAX);
    vector<int> parent(V, -1);
    vector<bool> inMST(V, false);

    key[0] = 0;

    long long totalCost = 0;

    cout << "Edge Weight" << endl;

    for (int count = 0; count < V; count++)
    {
        int u = -1;

        for (int v = 0; v < V; v++)
        {
            if (!inMST[v] &&
                (u == -1 || key[v] < key[u]))
            {
                u = v;
            }
        }

        if (u == -1 || key[u] == INT_MAX)
        {
            cout << "Graph is disconnected. MST does not exist."
                 << endl;
            return;
        }

        inMST[u] = true;

        if (parent[u] != -1)
        {
            cout << parent[u] << "-" << u
                 << " " << key[u] << endl;

            totalCost += key[u];
        }

        for (int v = 0; v < V; v++)
        {
            if (graph[u][v] != 0 &&
                !inMST[v] &&
                graph[u][v] < key[v])
            {
                key[v] = graph[u][v];
                parent[v] = u;
            }
        }
    }

    cout << "Total cost of MST = "
         << totalCost << endl;
}

int main()
{
    int V, E;
    cin >> V >> E;

    if (V <= 0 || E < 0)
        return 0;

    vector<vector<int>> graph(V, vector<int>(V, 0));

    for (int i = 0; i < E; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;

        if (graph[u][v] == 0 || w < graph[u][v])
        {
            graph[u][v] = w;
            graph[v][u] = w;
        }
    }

    primMST(graph, V);

    return 0;
}