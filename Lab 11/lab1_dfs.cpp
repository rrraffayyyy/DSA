#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Graph stored as an adjacency list (undirected)
class Graph {
private:
    int V;                          // number of vertices
    vector< vector<int> > adj;      // adj[u] = list of neighbours of u

    // Recursive helper: visits 'node', then recursively visits every
    // unvisited neighbour. 'depth' is only used to indent the trace.
    void dfsUtil(int node, vector<bool> &visited,
                 vector<int> &order, int depth) {
        visited[node] = true;
        order.push_back(node);
        cout << string(depth * 3, ' ') << "Visit " << node << endl;

        for (size_t i = 0; i < adj[node].size(); i++) {
            int next = adj[node][i];
            if (!visited[next]) {
                dfsUtil(next, visited, order, depth + 1);   // recursive call
            }
        }
    }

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

    // Starts the recursive DFS from the given vertex
    void dfs(int start) {
        vector<bool> visited(V, false);
        vector<int> order;
        cout << "Recursive DFS trace (starting from vertex "
             << start << "):" << endl;
        dfsUtil(start, visited, order, 0);

        cout << endl << "DFS order: ";
        for (size_t i = 0; i < order.size(); i++)
            cout << order[i] << " ";
        cout << endl;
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

    cout << "========== DFS (RECURSIVE METHOD) ==========" << endl << endl;
    g.display();
    cout << endl;
    g.dfs(0);

    return 0;
}
