/*
 * Question 1 : Depth First Search (DFS)
 * Graph      : Undirected graph with vertices A - H
 * Structure  : Adjacency list
 * Start      : Vertex A
 * Methods    : Recursive DFS and Iterative DFS (explicit stack)
 */
#include <iostream>
#include <vector>
#include <stack>
#include <string>
#include <algorithm>
using namespace std;

const int V = 8;                                   // number of vertices
const char NAME[V] = {'A','B','C','D','E','F','G','H'};

class Graph {
private:
    vector< vector<int> > adj;                     // adjacency list

public:
    Graph() : adj(V) {}

    // undirected edge: store it in both lists
    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // keep every list alphabetical so the visiting order is predictable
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

    // ---------- Method 1 : recursion ----------
    void dfsRecursive(int u, vector<bool>& visited,
                      vector<int>& order, int depth) {
        visited[u] = true;
        order.push_back(u);
        cout << "  " << string(depth * 3, ' ') << "Visit " << NAME[u] << '\n';

        for (size_t i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i];
            if (!visited[v])
                dfsRecursive(v, visited, order, depth + 1);
        }
    }

    // ---------- Method 2 : explicit stack ----------
    vector<int> dfsIterative(int start) {
        vector<bool> visited(V, false);
        vector<int> order;
        stack<int> st;
        st.push(start);

        while (!st.empty()) {
            int u = st.top();
            st.pop();
            if (visited[u]) continue;              // already processed
            visited[u] = true;
            order.push_back(u);

            // push neighbours in reverse so the smallest letter is popped first
            for (int i = (int)adj[u].size() - 1; i >= 0; i--)
                if (!visited[adj[u][i]])
                    st.push(adj[u][i]);
        }
        return order;
    }
};

void printOrder(const vector<int>& order) {
    for (size_t i = 0; i < order.size(); i++) {
        cout << NAME[order[i]];
        if (i + 1 < order.size()) cout << " -> ";
    }
    cout << '\n';
}

int main() {
    Graph g;
    // edges of the given graph (weights are ignored for DFS)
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

    cout << "========== DFS : ADJACENCY LIST ==========\n";
    g.printAdjacencyList();

    cout << "\n========== DFS (RECURSIVE) FROM A ==========\n";
    vector<bool> visited(V, false);
    vector<int> recOrder;
    g.dfsRecursive(0, visited, recOrder, 0);

    cout << "\n========== DFS (STACK) FROM A : RESULTS ==========\n";
    vector<int> stkOrder = g.dfsIterative(0);

    cout << "Recursive order : ";
    printOrder(recOrder);
    cout << "Stack order     : ";
    printOrder(stkOrder);
    cout << (recOrder == stkOrder ? "Both methods give the same traversal."
                                  : "Traversals differ!") << '\n';
    cout << "Total vertices visited: " << recOrder.size() << '\n';
    return 0;
}
