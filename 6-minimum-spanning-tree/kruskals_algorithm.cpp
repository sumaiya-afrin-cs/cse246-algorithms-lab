/*
 * Problem 03: Kruskal's Algorithm
 *
 * Find the minimum spanning tree of a weighted,
 * undirected graph using Kruskal's algorithm.
 *
 * Sort edges by weight and use Disjoint Set Union
 * (DSU) to detect and reject cycles.
 *
 * Display the decision for each examined edge,
 * the total MST cost and the number of rejected edges.
 */

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge
{
    int u;
    int v;
    int weight;
};

vector<int> parent;
vector<int> rankSet;

int findSet(int v)
{
    if (parent[v] == v)
        return v;

    return parent[v] = findSet(parent[v]);
}

bool unionSet(int a, int b)
{
    a = findSet(a);
    b = findSet(b);

    if (a == b)
        return false;

    if (rankSet[a] < rankSet[b])
        swap(a, b);

    parent[b] = a;

    if (rankSet[a] == rankSet[b])
        rankSet[a]++;

    return true;
}

bool compare(Edge a, Edge b)
{
    return a.weight < b.weight;
}

void kruskalMST(vector<Edge>& edges, int V)
{
    stable_sort(edges.begin(), edges.end(), compare);

    parent.resize(V);
    rankSet.assign(V, 0);

    for (int i = 0; i < V; i++)
        parent[i] = i;

    long long totalCost = 0;
    int accepted = 0;
    int rejected = 0;

    cout << "Edge Weight Decision" << endl;

    for (const Edge& edge : edges)
    {
        if (accepted == V - 1)
            break;

        cout << edge.u << "-" << edge.v
             << " " << edge.weight << " ";

        if (unionSet(edge.u, edge.v))
        {
            cout << "Accepted" << endl;

            totalCost += edge.weight;
            accepted++;
        }
        else
        {
            cout << "Rejected (cycle)" << endl;
            rejected++;
        }
    }

    if (accepted != V - 1)
    {
        cout << "Graph is disconnected. MST does not exist."
             << endl;
        return;
    }

    cout << "Total cost of MST = "
         << totalCost << endl;

    cout << "Number of rejected edges = "
         << rejected << endl;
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

    kruskalMST(edges, V);

    return 0;
}