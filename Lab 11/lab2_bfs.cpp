#include <iostream>
#include <vector>
#include <queue>
using namespace std;

// Graph stored as an adjacency list (undirected)
class Graph {
private:
    int V;
    vector< vector<int> > adj;

public:
    Graph(int vertices) {
        V = vertices;
        adj.resize(V);
    }

    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void display() {
        cout << "Adjacency List:" << endl;
        for (int i = 0; i < V; i++) {
            cout << "  " << i << " -> ";
            for (size_t j = 0; j < adj[i].size(); j++)
                cout << adj[i][j] << " ";
            cout << endl;
        }
    }

    // Breadth First Search using a queue
    void bfs(int start) {
        vector<bool> visited(V, false);
        vector<int> level(V, -1);       // edges away from start
        queue<int> q;

        visited[start] = true;
        level[start] = 0;
        q.push(start);

        cout << "BFS order (starting from vertex " << start << "): ";
        while (!q.empty()) {
            int node = q.front();       // take the front vertex
            q.pop();
            cout << node << " ";

            for (size_t i = 0; i < adj[node].size(); i++) {
                int next = adj[node][i];
                if (!visited[next]) {
                    visited[next] = true;       // mark when enqueued
                    level[next] = level[node] + 1;
                    q.push(next);
                }
            }
        }
        cout << endl << endl;

        cout << "Level (distance) of each vertex from "
             << start << ":" << endl;
        for (int i = 0; i < V; i++)
            cout << "  Vertex " << i << " : level " << level[i] << endl;
    }
};

int main() {
    Graph g(7);
    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(1, 4);
    g.addEdge(2, 5);
    g.addEdge(2, 6);
    g.addEdge(4, 6);

    cout << "============== BFS (USING QUEUE) ==============" << endl << endl;
    g.display();
    cout << endl;
    g.bfs(0);

    return 0;
}
