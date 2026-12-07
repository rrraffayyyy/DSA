#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <climits>
#include <algorithm>
using namespace std;

// One road (edge) from a location to a neighbouring location
struct Edge {
    int to;         // index of the neighbouring location
    int weight;     // distance in metres
};

// Graph part of the Campus Navigation project (undirected, weighted)
class Graph {
private:
    vector<string> names;               // names[i] = name of location i
    vector< vector<Edge> > adj;         // adjacency list

    int findIndex(const string &name) {
        for (size_t i = 0; i < names.size(); i++)
            if (names[i] == name) return (int)i;
        return -1;
    }

    // Recursive DFS helper: stores the visiting order
    void dfsUtil(int node, vector<bool> &visited, vector<int> &order) {
        visited[node] = true;
        order.push_back(node);
        for (size_t i = 0; i < adj[node].size(); i++) {
            int next = adj[node][i].to;
            if (!visited[next])
                dfsUtil(next, visited, order);
        }
    }

    void printOrder(const vector<int> &order) {
        for (size_t i = 0; i < order.size(); i++) {
            cout << names[order[i]];
            if (i + 1 < order.size()) cout << " -> ";
        }
        cout << endl;
    }

public:
    void addVertex(const string &name) {
        if (findIndex(name) != -1) return;          // already exists
        names.push_back(name);
        adj.push_back(vector<Edge>());
    }

    void addEdge(const string &a, const string &b, int weight) {
        int u = findIndex(a), v = findIndex(b);
        if (u == -1 || v == -1) {
            cout << "Error: location not found." << endl;
            return;
        }
        Edge e1 = {v, weight};
        Edge e2 = {u, weight};
        adj[u].push_back(e1);
        adj[v].push_back(e2);
    }

    void removeEdge(const string &a, const string &b) {
        int u = findIndex(a), v = findIndex(b);
        if (u == -1 || v == -1) return;
        for (size_t i = 0; i < adj[u].size(); i++)
            if (adj[u][i].to == v) {
                adj[u].erase(adj[u].begin() + i);
                break;
            }
        for (size_t i = 0; i < adj[v].size(); i++)
            if (adj[v][i].to == u) {
                adj[v].erase(adj[v].begin() + i);
                break;
            }
    }

    void display() {
        cout << "Campus Map (location -> neighbour [metres]):" << endl;
        for (size_t i = 0; i < names.size(); i++) {
            cout << "  " << names[i] << " -> ";
            for (size_t j = 0; j < adj[i].size(); j++) {
                cout << names[adj[i][j].to]
                     << " [" << adj[i][j].weight << "]";
                if (j + 1 < adj[i].size()) cout << ", ";
            }
            cout << endl;
        }
    }

    // Recursive DFS traversal
    void dfs(const string &start) {
        int s = findIndex(start);
        if (s == -1) return;
        vector<bool> visited(names.size(), false);
        vector<int> order;
        dfsUtil(s, visited, order);
        cout << "DFS : ";
        printOrder(order);
    }

    // BFS traversal using a queue
    void bfs(const string &start) {
        int s = findIndex(start);
        if (s == -1) return;
        vector<bool> visited(names.size(), false);
        vector<int> order;
        queue<int> q;
        visited[s] = true;
        q.push(s);
        while (!q.empty()) {
            int node = q.front();
            q.pop();
            order.push_back(node);
            for (size_t i = 0; i < adj[node].size(); i++) {
                int next = adj[node][i].to;
                if (!visited[next]) {
                    visited[next] = true;
                    q.push(next);
                }
            }
        }
        cout << "BFS : ";
        printOrder(order);
    }

    // Checks if two locations are connected (BFS)
    bool hasPath(const string &a, const string &b) {
        int s = findIndex(a), t = findIndex(b);
        if (s == -1 || t == -1) return false;
        vector<bool> visited(names.size(), false);
        queue<int> q;
        visited[s] = true;
        q.push(s);
        while (!q.empty()) {
            int node = q.front();
            q.pop();
            if (node == t) return true;
            for (size_t i = 0; i < adj[node].size(); i++) {
                int next = adj[node][i].to;
                if (!visited[next]) { visited[next] = true; q.push(next); }
            }
        }
        return false;
    }

    // Shortest route by distance (Dijkstra's algorithm)
    void shortestRoute(const string &from, const string &to) {
        int s = findIndex(from), t = findIndex(to);
        if (s == -1 || t == -1) {
            cout << "Error: location not found." << endl;
            return;
        }
        int n = (int)names.size();
        vector<int> dist(n, INT_MAX), parent(n, -1);
        vector<bool> done(n, false);
        dist[s] = 0;

        for (int count = 0; count < n; count++) {
            int u = -1;
            for (int i = 0; i < n; i++)
                if (!done[i] && dist[i] != INT_MAX &&
                    (u == -1 || dist[i] < dist[u]))
                    u = i;
            if (u == -1) break;
            done[u] = true;
            for (size_t j = 0; j < adj[u].size(); j++) {
                int v = adj[u][j].to;
                int w = adj[u][j].weight;
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                }
            }
        }

        cout << "Route " << from << " to " << to << ": ";
        if (dist[t] == INT_MAX) {
            cout << "no route available." << endl;
            return;
        }
        vector<int> path;
        for (int v = t; v != -1; v = parent[v]) path.push_back(v);
        reverse(path.begin(), path.end());
        for (size_t i = 0; i < path.size(); i++) {
            cout << names[path[i]];
            if (i + 1 < path.size()) cout << " -> ";
        }
        cout << "  (" << dist[t] << " m)" << endl;
    }
};

int main() {
    Graph campus;
    campus.addVertex("Main Gate");
    campus.addVertex("Admin Block");
    campus.addVertex("Library");
    campus.addVertex("CS Dept");
    campus.addVertex("Cafeteria");
    campus.addVertex("Hostel");
    campus.addVertex("Sports");

    campus.addEdge("Main Gate", "Admin Block", 150);
    campus.addEdge("Main Gate", "Library", 200);
    campus.addEdge("Admin Block", "CS Dept", 120);
    campus.addEdge("Library", "CS Dept", 100);
    campus.addEdge("Library", "Cafeteria", 180);
    campus.addEdge("CS Dept", "Cafeteria", 90);
    campus.addEdge("Cafeteria", "Hostel", 250);
    campus.addEdge("Cafeteria", "Sports", 300);
    campus.addEdge("Hostel", "Sports", 140);

    cout << "========== CAMPUS NAVIGATION GRAPH ==========" << endl << endl;
    campus.display();

    cout << endl << "--- Traversals from Main Gate ---" << endl;
    campus.dfs("Main Gate");
    campus.bfs("Main Gate");

    cout << endl << "--- Shortest routes ---" << endl;
    campus.shortestRoute("Main Gate", "Hostel");
    campus.shortestRoute("Library", "Sports");

    cout << endl << "--- Cafeteria-Hostel road closed ---" << endl;
    campus.removeEdge("Cafeteria", "Hostel");
    campus.shortestRoute("Main Gate", "Hostel");

    cout << endl << "--- Hostel-Sports road also closed ---" << endl;
    campus.removeEdge("Hostel", "Sports");
    cout << "Is Hostel reachable from Main Gate? "
         << (campus.hasPath("Main Gate", "Hostel") ? "Yes" : "No") << endl;
    campus.shortestRoute("Main Gate", "Hostel");

    return 0;
}
