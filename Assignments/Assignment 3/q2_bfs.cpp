/*
 * Question 2 : Breadth First Search (BFS)
 * Graph      : Same undirected graph with vertices A - H
 * Structure  : Adjacency list
 * Start      : Vertex A
 * Method     : Queue (FIFO)
 */
#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <iomanip>
#include <algorithm>
using namespace std;

const int V = 8;
const char NAME[V] = {'A','B','C','D','E','F','G','H'};

class Graph {
private:
    vector< vector<int> > adj;

public:
    Graph() : adj(V) {}

    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void sortNeighbours() {
        for (int i = 0; i < V; i++)
            sort(adj[i].begin(), adj[i].end());
    }

    void printAdjacencyList() const {
        for (int u = 0; u < V; u++) {
            cout << "  " << NAME[u] << " -> ";
            for (size_t i = 0; i < adj[u].size(); i++)
                cout << NAME[adj[u][i]] << ' ';
            cout << '\n';
        }
    }

    // prints the queue contents, e.g.  [B C D]
    static void printQueue(queue<int> q) {
        cout << "[";
        bool first = true;
        while (!q.empty()) {
            if (!first) cout << ' ';
            cout << NAME[q.front()];
            q.pop();
            first = false;
        }
        cout << "]";
    }

    vector<int> bfs(int start, vector<int>& level) {
        vector<bool> visited(V, false);
        vector<int> order;
        queue<int> q;
        level.assign(V, -1);

        visited[start] = true;
        level[start] = 0;
        q.push(start);

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);

            string added;                          // vertices discovered now
            for (size_t i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i];
                if (!visited[v]) {                 // first time we see v
                    visited[v] = true;
                    level[v] = level[u] + 1;
                    q.push(v);
                    added += NAME[v];
                    added += ' ';
                }
            }
            if (added.empty()) added = "-";

            cout << "  Dequeue " << NAME[u] << "  | discovered: "
                 << left << setw(7) << added << "| queue: ";
            printQueue(q);
            cout << '\n';
        }
        return order;
    }
};

int main() {
    Graph g;
    g.addEdge(0, 1);   // A - B
    g.addEdge(0, 2);   // A - C
    g.addEdge(0, 3);   // A - D
    g.addEdge(1, 3);   // B - D
    g.addEdge(1, 7);   // B - H
    g.addEdge(2, 3);   // C - D
    g.addEdge(2, 4);   // C - E
    g.addEdge(3, 4);   // D - E
    g.addEdge(3, 5);   // D - F
    g.addEdge(4, 6);   // E - G
    g.addEdge(6, 7);   // G - H
    g.sortNeighbours();

    cout << "========== BFS : ADJACENCY LIST ==========\n";
    g.printAdjacencyList();

    cout << "\n========== BFS FROM A (QUEUE TRACE) ==========\n";
    vector<int> level;
    vector<int> order = g.bfs(0, level);

    cout << "\n========== BFS TRAVERSAL ORDER ==========\n";
    cout << "  ";
    for (size_t i = 0; i < order.size(); i++) {
        cout << NAME[order[i]];
        if (i + 1 < order.size()) cout << " -> ";
    }
    cout << "\n\n  Level (edges away from A):\n";
    for (int d = 0; d <= 3; d++) {
        cout << "    Level " << d << " : ";
        for (int v = 0; v < V; v++)
            if (level[v] == d) cout << NAME[v] << ' ';
        cout << '\n';
    }
    cout << "\nTotal vertices visited: " << order.size() << '\n';
    return 0;
}
