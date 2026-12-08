/*
 * Question 3 : Dijkstra's Shortest Path Algorithm
 * Graph      : Undirected weighted graph with vertices A - H
 * Structure  : Weighted adjacency list  (neighbour, weight)
 * Source     : Vertex A
 * Method     : Min priority queue (min-heap)
 */
#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <iomanip>
#include <climits>
#include <algorithm>
using namespace std;

const int V = 8;
const int INF = INT_MAX;
const char NAME[V] = {'A','B','C','D','E','F','G','H'};

typedef pair<int,int> P;                           // (distance, vertex)

class WeightedGraph {
private:
    vector< vector<P> > adj;                       // adj[u] = {(v, w), ...}

public:
    WeightedGraph() : adj(V) {}

    void addEdge(int u, int v, int w) {
        adj[u].push_back(P(v, w));
        adj[v].push_back(P(u, w));
    }

    void printAdjacencyList() const {
        for (int u = 0; u < V; u++) {
            cout << "  " << NAME[u] << " -> ";
            for (size_t i = 0; i < adj[u].size(); i++)
                cout << NAME[adj[u][i].first] << "(" << adj[u][i].second << ") ";
            cout << '\n';
        }
    }

    void dijkstra(int src, vector<int>& dist, vector<int>& parent) {
        dist.assign(V, INF);
        parent.assign(V, -1);

        // min-heap ordered by the smallest distance
        priority_queue<P, vector<P>, greater<P> > pq;
        dist[src] = 0;
        pq.push(P(0, src));

        while (!pq.empty()) {
            P top = pq.top();
            pq.pop();
            int d = top.first, u = top.second;

            if (d > dist[u]) {                     // outdated queue entry
                cout << "  Skip outdated entry (" << NAME[u] << ", " << d << ")\n";
                continue;
            }
            cout << "  Extract " << NAME[u] << " (dist = " << d << ")\n";

            for (size_t i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i].first;
                int w = adj[u][i].second;
                if (dist[u] + w < dist[v]) {       // shorter route found
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                    pq.push(P(dist[v], v));
                    cout << "      relax " << NAME[u] << "-" << NAME[v]
                         << " : dist[" << NAME[v] << "] = " << dist[v] << '\n';
                }
            }
        }
    }
};

// builds the path text by walking the parent links backwards
string buildPath(const vector<int>& parent, int v) {
    vector<int> path;
    for (int x = v; x != -1; x = parent[x]) path.push_back(x);
    reverse(path.begin(), path.end());

    string s;
    for (size_t i = 0; i < path.size(); i++) {
        s += NAME[path[i]];
        if (i + 1 < path.size()) s += " -> ";
    }
    return s;
}

int main() {
    WeightedGraph g;
    g.addEdge(0, 1, 1);    // A - B  (1)
    g.addEdge(0, 2, 2);    // A - C  (2)
    g.addEdge(0, 3, 3);    // A - D  (3)
    g.addEdge(1, 3, 5);    // B - D  (5)
    g.addEdge(1, 7, 12);   // B - H  (12)
    g.addEdge(2, 3, 2);    // C - D  (2)
    g.addEdge(2, 4, 4);    // C - E  (4)
    g.addEdge(3, 4, 1);    // D - E  (1)
    g.addEdge(3, 5, 1);    // D - F  (1)
    g.addEdge(4, 6, 6);    // E - G  (6)
    g.addEdge(6, 7, 2);    // G - H  (2)

    cout << "========== WEIGHTED ADJACENCY LIST ==========\n";
    g.printAdjacencyList();

    cout << "\n========== DIJKSTRA TRACE (SOURCE = A) ==========\n";
    vector<int> dist, parent;
    g.dijkstra(0, dist, parent);

    cout << "\n========== SHORTEST DISTANCES FROM A ==========\n";
    cout << left << "  " << setw(8) << "Vertex" << setw(10) << "Distance"
         << "Path\n";
    cout << "  " << string(46, '-') << '\n';
    for (int v = 0; v < V; v++) {
        cout << "  " << setw(8) << NAME[v] << setw(10) << dist[v]
             << buildPath(parent, v) << '\n';
    }
    return 0;
}
