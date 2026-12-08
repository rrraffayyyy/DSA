/*
 * Question 4 : Kahn's Algorithm (Topological Sort)
 * Graph      : Directed graph with vertices A - H
 * Structure  : Adjacency list + indegree array + queue
 * Extra      : Cycle detection (a cycle exists if fewer than V vertices
 *              can be removed from the queue)
 */
#include <iostream>
#include <vector>
#include <queue>
#include <string>
using namespace std;

const int V = 8;
const char NAME[V] = {'A','B','C','D','E','F','G','H'};

class DirectedGraph {
private:
    vector< vector<int> > adj;

public:
    DirectedGraph() : adj(V) {}

    void addEdge(int u, int v) { adj[u].push_back(v); }   // u -> v

    void printAdjacencyList() const {
        for (int u = 0; u < V; u++) {
            cout << "  " << NAME[u] << " -> ";
            if (adj[u].empty()) cout << "(none)";
            for (size_t i = 0; i < adj[u].size(); i++)
                cout << NAME[adj[u][i]] << ' ';
            cout << '\n';
        }
    }

    // returns true when the graph is acyclic; order receives the result
    bool kahn(vector<int>& order, bool trace) {
        // Step 1 : calculate indegree of every vertex
        vector<int> indegree(V, 0);
        for (int u = 0; u < V; u++)
            for (size_t i = 0; i < adj[u].size(); i++)
                indegree[adj[u][i]]++;

        if (trace) {
            cout << "  Indegrees : ";
            for (int v = 0; v < V; v++)
                cout << NAME[v] << "=" << indegree[v] << "  ";
            cout << '\n';
        }

        // Step 2 : push every vertex with indegree 0 into the queue
        queue<int> q;
        for (int v = 0; v < V; v++)
            if (indegree[v] == 0) q.push(v);

        // Step 3 : repeatedly remove a vertex and reduce neighbours' indegree
        order.clear();
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);
            if (trace) cout << "  Remove " << NAME[u] << " :";

            for (size_t i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i];
                indegree[v]--;
                if (trace) cout << "  " << NAME[v] << "=" << indegree[v];
                if (indegree[v] == 0) {
                    q.push(v);
                    if (trace) cout << "(queued)";
                }
            }
            if (trace) cout << '\n';
        }

        // Step 4 : cycle detection
        if ((int)order.size() != V) {
            cout << "  Vertices that could not be ordered : ";
            for (int v = 0; v < V; v++)
                if (indegree[v] > 0) cout << NAME[v] << ' ';
            cout << '\n';
            return false;
        }
        return true;
    }
};

void printOrder(const vector<int>& order) {
    cout << "  ";
    for (size_t i = 0; i < order.size(); i++) {
        cout << NAME[order[i]];
        if (i + 1 < order.size()) cout << " -> ";
    }
    cout << '\n';
}

int main() {
    DirectedGraph g;
    g.addEdge(0, 1);   // A -> B
    g.addEdge(1, 3);   // B -> D
    g.addEdge(0, 3);   // A -> D
    g.addEdge(0, 2);   // A -> C
    g.addEdge(3, 4);   // D -> E
    g.addEdge(3, 5);   // D -> F
    g.addEdge(3, 2);   // D -> C
    g.addEdge(4, 2);   // E -> C
    g.addEdge(4, 6);   // E -> G
    g.addEdge(1, 7);   // B -> H
    g.addEdge(7, 6);   // H -> G

    cout << "========== DIRECTED ADJACENCY LIST ==========\n";
    g.printAdjacencyList();

    cout << "\n========== KAHN'S ALGORITHM (TRACE) ==========\n";
    vector<int> order;
    bool acyclic = g.kahn(order, true);

    cout << "\n========== TOPOLOGICAL ORDERING ==========\n";
    printOrder(order);
    cout << (acyclic ? "  Result : NO cycle detected (valid DAG)\n"
                     : "  Result : CYCLE detected\n");

    // ---- second test: add edge G -> B to create the cycle B-D-E-G-B ----
    cout << "\n========== TEST 2 : ADD EDGE G -> B ==========\n";
    g.addEdge(6, 1);
    vector<int> order2;
    bool acyclic2 = g.kahn(order2, false);
    cout << "  Vertices ordered : " << order2.size() << " of " << V << '\n';
    cout << (acyclic2 ? "  Result : NO cycle detected\n"
                      : "  Result : CYCLE detected, no topological order\n");
    return 0;
}
