/*
 * Lab Task 1 : MST part of the project (Campus Route Finder)
 * Project    : Campus Navigation / Route Finder
 * Goal       : Cheapest set of roads that connects ALL campus locations
 * Algorithms : Kruskal (sorted edges + disjoint set union)
 *              Prim    (priority queue, grows from a start location)
 * Extras     : start location is searched by name with a hash table,
 *              total cost is compared with building every road
 */
#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

string toLower(string s) {
    for (size_t i = 0; i < s.size(); i++) s[i] = tolower(s[i]);
    return s;
}

// ---------- hash table with chaining (lower-case name -> location ID)
struct HNode {
    string key;
    int value;
    HNode* next;
    HNode(string k, int v) : key(k), value(v), next(NULL) {}
};

class HashTable {
    HNode** table;
    int size;
    int hashFunction(const string& key) const {
        long long h = 0;
        for (size_t i = 0; i < key.length(); i++)
            h = (h * 31 + key[i]) % size;
        return (int)h;
    }
public:
    HashTable(int s) : size(s) {
        table = new HNode*[size];
        for (int i = 0; i < size; i++) table[i] = NULL;
    }
    void insert(const string& key, int value) {
        int idx = hashFunction(key);
        HNode* n = new HNode(key, value);
        n->next = table[idx];
        table[idx] = n;
    }
    int search(const string& key) const {
        for (HNode* cur = table[hashFunction(key)]; cur != NULL; cur = cur->next)
            if (cur->key == key) return cur->value;
        return -1;
    }
};

// ---------- disjoint set union (used by Kruskal to detect cycles)
class DSU {
    vector<int> parent, rnk;
public:
    DSU(int n) : parent(n), rnk(n, 0) {
        for (int i = 0; i < n; i++) parent[i] = i;
    }
    int find(int x) {                       // with path compression
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }
    bool unite(int a, int b) {              // false if already connected
        a = find(a); b = find(b);
        if (a == b) return false;
        if (rnk[a] < rnk[b]) swap(a, b);
        parent[b] = a;
        if (rnk[a] == rnk[b]) rnk[a]++;
        return true;
    }
};

struct Edge { int u, v, w; };

bool byWeight(const Edge& a, const Edge& b) { return a.w < b.w; }

// ---------- the project
class RouteFinder {
    vector<string> names;
    vector<Edge> edges;                     // list of all roads
    vector< vector< pair<int,int> > > adj;  // adjacency list (to, distance)
    HashTable index;
public:
    RouteFinder() : index(7) {}

    void addLocation(const string& name) {
        names.push_back(name);
        adj.push_back(vector< pair<int,int> >());
        index.insert(toLower(name), (int)names.size() - 1);
    }
    void addRoad(int a, int b, int d) {
        Edge e = {a, b, d};
        edges.push_back(e);
        adj[a].push_back(make_pair(b, d));
        adj[b].push_back(make_pair(a, d));
    }

    int totalOfAllRoads() const {
        int t = 0;
        for (size_t i = 0; i < edges.size(); i++) t += edges[i].w;
        return t;
    }

    // ---------------- KRUSKAL ----------------
    int kruskal() const {
        vector<Edge> sorted = edges;
        stable_sort(sorted.begin(), sorted.end(), byWeight);   // step 1: sort roads

        DSU dsu((int)names.size());
        int total = 0, taken = 0;
        cout << "  Roads in increasing order of distance:\n";
        for (size_t i = 0; i < sorted.size(); i++) {
            Edge e = sorted[i];
            cout << "   " << names[e.u] << " - " << names[e.v]
                 << " (" << e.w << " m)  ";
            if (dsu.unite(e.u, e.v)) {              // step 2: no cycle -> take it
                cout << "ACCEPTED\n";
                total += e.w;
                taken++;
            } else {
                cout << "rejected (would form a cycle)\n";
            }
            if (taken == (int)names.size() - 1) {   // step 3: V-1 roads are enough
                cout << "   ... " << names.size() - 1 << " roads selected, stop.\n";
                break;
            }
        }
        return total;
    }

    // ---------------- PRIM ----------------
    int prim(int start) const {
        int n = (int)names.size();
        vector<bool> inTree(n, false);
        vector<int> best(n, 1000000), parent(n, -1);
        typedef pair<int,int> P;
        priority_queue<P, vector<P>, greater<P> > pq;

        best[start] = 0;
        pq.push(make_pair(0, start));
        int total = 0;
        while (!pq.empty()) {
            int d = pq.top().first, u = pq.top().second;
            pq.pop();
            if (inTree[u]) continue;
            inTree[u] = true;
            total += d;
            if (parent[u] != -1)
                cout << "   " << names[parent[u]] << " - " << names[u]
                     << " (" << d << " m)\n";
            for (size_t i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i].first, w = adj[u][i].second;
                if (!inTree[v] && w < best[v]) {
                    best[v] = w;
                    parent[v] = u;
                    pq.push(make_pair(w, v));
                }
            }
        }
        return total;
    }

    int findLocation(const string& name) const { return index.search(toLower(name)); }
    int locations() const { return (int)names.size(); }
    int roads() const { return (int)edges.size(); }
};

int main() {
    RouteFinder rf;
    string place[] = {"Main Gate", "Admin Block", "Library", "CS Department",
                      "Cafeteria", "Mosque", "Hostel", "Sports Ground",
                      "Auditorium", "Parking"};
    for (int i = 0; i < 10; i++) rf.addLocation(place[i]);

    rf.addRoad(0, 1, 120);  rf.addRoad(0, 9, 60);   rf.addRoad(1, 2, 90);
    rf.addRoad(1, 4, 150);  rf.addRoad(2, 3, 70);   rf.addRoad(2, 8, 110);
    rf.addRoad(3, 4, 80);   rf.addRoad(4, 5, 100);  rf.addRoad(4, 6, 200);
    rf.addRoad(5, 6, 90);   rf.addRoad(6, 7, 130);  rf.addRoad(8, 7, 180);
    rf.addRoad(9, 1, 100);

    int all = rf.totalOfAllRoads();
    cout << "========== CAMPUS MAP ==========\n";
    cout << "  Locations: " << rf.locations() << "   Roads: " << rf.roads() << "\n";
    cout << "  Cost of building every road : " << all << " m\n";

    cout << "\n========== KRUSKAL'S MST ==========\n";
    int k = rf.kruskal();
    cout << "  Total length of MST (Kruskal) = " << k << " m\n";

    cout << "\n========== PRIM'S MST (start searched by name) ==========\n";
    string startName = "main gate";
    int s = rf.findLocation(startName);
    cout << "  Start location \"" << startName << "\" found, ID = " << s << "\n";
    int p = rf.prim(s);
    cout << "  Total length of MST (Prim)    = " << p << " m\n";

    cout << "\n========== COMPARISON ==========\n";
    cout << "  Kruskal = " << k << " m, Prim = " << p << " m -> "
         << (k == p ? "both give the same minimum cost" : "MISMATCH") << "\n";
    cout << "  Roads needed: " << rf.locations() - 1 << " of " << rf.roads() << "\n";
    cout << "  Saving compared with building every road: " << all - k << " m ("
         << (all - k) * 100 / all << "%)\n";

    cout << "\n========== SEARCH TEST ==========\n";
    string bad = "Swimming Pool";
    if (rf.findLocation(bad) == -1)
        cout << "  Start location \"" << bad << "\" not found, Prim not run.\n";
    return 0;
}
