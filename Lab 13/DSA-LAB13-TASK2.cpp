/*
 * Lab Task 2 : Applying searching in the Project (Route Finder)
 * Project    : Campus Navigation / Route Finder
 * Structures : Graph (adjacency list) + Hash table with chaining
 * Searches   : 1) location by name   (hash table, O(1) average)
 *              2) location by ID     (array index, O(1))
 *              3) location by part of a name (linear search)
 *              4) road between two locations (adjacency list search)
 *              5) shortest route between two searched locations (Dijkstra)
 */
#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>
using namespace std;

// ---------- helper: names are stored in lower case so search ignores case
string toLower(string s) {
    for (size_t i = 0; i < s.size(); i++) s[i] = tolower(s[i]);
    return s;
}

// ---------- hash table with chaining (name -> location ID)
struct Node {
    string key;
    int value;
    Node* next;
    Node(string k, int v) : key(k), value(v), next(NULL) {}
};

class HashTable {
    Node** table;
    int size;
    int hashFunction(const string& key) const {
        long long h = 0;
        for (size_t i = 0; i < key.length(); i++)
            h = (h * 31 + key[i]) % size;
        return (int)h;
    }
public:
    HashTable(int s) : size(s) {
        table = new Node*[size];
        for (int i = 0; i < size; i++) table[i] = NULL;
    }
    void insert(const string& key, int value) {
        int idx = hashFunction(key);
        Node* n = new Node(key, value);
        n->next = table[idx];
        table[idx] = n;
    }
    // search returns the ID, or -1 ; steps counts the key comparisons made
    int search(const string& key, int& steps) const {
        steps = 0;
        for (Node* cur = table[hashFunction(key)]; cur != NULL; cur = cur->next) {
            steps++;
            if (cur->key == key) return cur->value;
        }
        return -1;
    }
    bool remove(const string& key) {            // deletion method from Task 1
        int idx = hashFunction(key);
        Node* cur = table[idx];
        Node* prev = NULL;
        while (cur != NULL && cur->key != key) { prev = cur; cur = cur->next; }
        if (cur == NULL) return false;
        if (prev == NULL) table[idx] = cur->next;
        else prev->next = cur->next;
        delete cur;
        return true;
    }
};

// ---------- the project : map of the campus
struct Road { int to; int dist; };

class RouteFinder {
    vector<string> names;              // names[id] = real name of the location
    vector< vector<Road> > adj;        // adjacency list
    HashTable index;                   // lower-case name -> id
public:
    RouteFinder() : index(7) {}

    int addLocation(const string& name) {
        names.push_back(name);
        adj.push_back(vector<Road>());
        int id = (int)names.size() - 1;
        index.insert(toLower(name), id);
        return id;
    }
    void addRoad(int a, int b, int d) {
        Road r1 = {b, d}; Road r2 = {a, d};
        adj[a].push_back(r1);
        adj[b].push_back(r2);
    }

    // ----- Search 1 : by name using the hash table
    int searchByName(const string& name) const {
        int steps;
        int id = index.search(toLower(name), steps);
        cout << "  Search by name  \"" << name << "\" : ";
        if (id == -1) cout << "NOT FOUND (comparisons: " << steps << ")\n";
        else cout << "found, ID = " << id << " (comparisons: " << steps << ")\n";
        return id;
    }

    // ----- Search 2 : by ID (direct array access)
    void searchByID(int id) const {
        cout << "  Search by ID    " << id << " : ";
        if (id < 0 || id >= (int)names.size()) { cout << "INVALID ID\n"; return; }
        cout << names[id] << "\n";
    }

    // ----- Search 3 : by part of a name (linear search over all locations)
    void searchByText(const string& text) const {
        cout << "  Search by text  \"" << text << "\" : ";
        string t = toLower(text);
        int found = 0;
        for (size_t i = 0; i < names.size(); i++) {
            if (toLower(names[i]).find(t) != string::npos) {
                if (found > 0) cout << ", ";
                cout << names[i];
                found++;
            }
        }
        if (found == 0) cout << "no match";
        cout << "  (comparisons: " << names.size() << ")\n";
    }

    // ----- Search 4 : is there a direct road between two locations?
    void searchRoad(const string& a, const string& b) const {
        int steps;
        int u = index.search(toLower(a), steps);
        int v = index.search(toLower(b), steps);
        cout << "  Road " << a << " <-> " << b << " : ";
        if (u == -1 || v == -1) { cout << "one of the locations does not exist\n"; return; }
        for (size_t i = 0; i < adj[u].size(); i++) {
            if (adj[u][i].to == v) {
                cout << "direct road, " << adj[u][i].dist << " m\n";
                return;
            }
        }
        cout << "no direct road\n";
    }

    // ----- Search 5 : show every road that leaves a searched location
    void showConnections(const string& name) const {
        int id = searchByName(name);
        if (id == -1) return;
        for (size_t i = 0; i < adj[id].size(); i++)
            cout << "      -> " << names[adj[id][i].to] << " (" << adj[id][i].dist << " m)\n";
    }

    // ----- Search 6 : shortest route between two searched locations
    void shortestRoute(const string& from, const string& to) const {
        int steps;
        int s = index.search(toLower(from), steps);
        int t = index.search(toLower(to), steps);
        cout << "  Route " << from << " -> " << to << " : ";
        if (s == -1 || t == -1) { cout << "location not found\n"; return; }

        int n = (int)names.size();
        vector<int> dist(n, INT_MAX), parent(n, -1);
        priority_queue< pair<int,int>, vector< pair<int,int> >, greater< pair<int,int> > > pq;
        dist[s] = 0;
        pq.push(make_pair(0, s));
        while (!pq.empty()) {
            int d = pq.top().first, u = pq.top().second;
            pq.pop();
            if (d > dist[u]) continue;
            for (size_t i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i].to, w = adj[u][i].dist;
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                    pq.push(make_pair(dist[v], v));
                }
            }
        }
        if (dist[t] == INT_MAX) { cout << "no route exists\n"; return; }
        vector<int> path;
        for (int x = t; x != -1; x = parent[x]) path.push_back(x);
        reverse(path.begin(), path.end());
        for (size_t i = 0; i < path.size(); i++) {
            cout << names[path[i]];
            if (i + 1 < path.size()) cout << " -> ";
        }
        cout << "\n      Total distance = " << dist[t] << " m\n";
    }

    // close a location : remove it from the hash table (uses Task 1 deletion)
    void closeLocation(const string& name) {
        cout << "  Closing \"" << name << "\" ... ";
        if (index.remove(toLower(name))) cout << "removed from the search index\n";
        else cout << "not found\n";
    }
};

int main() {
    RouteFinder rf;
    string place[] = {"Main Gate", "Admin Block", "Library", "CS Department",
                      "Cafeteria", "Mosque", "Hostel", "Sports Ground",
                      "Auditorium", "Parking"};
    for (int i = 0; i < 10; i++) rf.addLocation(place[i]);

    // roads of the campus map (distance in metres)
    rf.addRoad(0, 1, 120);  // Main Gate     - Admin Block
    rf.addRoad(0, 9, 60);   // Main Gate     - Parking
    rf.addRoad(1, 2, 90);   // Admin Block   - Library
    rf.addRoad(1, 4, 150);  // Admin Block   - Cafeteria
    rf.addRoad(2, 3, 70);   // Library       - CS Department
    rf.addRoad(2, 8, 110);  // Library       - Auditorium
    rf.addRoad(3, 4, 80);   // CS Department - Cafeteria
    rf.addRoad(4, 5, 100);  // Cafeteria     - Mosque
    rf.addRoad(4, 6, 200);  // Cafeteria     - Hostel
    rf.addRoad(5, 6, 90);   // Mosque        - Hostel
    rf.addRoad(6, 7, 130);  // Hostel        - Sports Ground
    rf.addRoad(8, 7, 180);  // Auditorium    - Sports Ground
    rf.addRoad(9, 1, 100);  // Parking       - Admin Block

    cout << "========== SEARCH BY NAME (HASH TABLE) ==========\n";
    rf.searchByName("Library");
    rf.searchByName("cs department");     // lower case also works
    rf.searchByName("Swimming Pool");     // not in the map

    cout << "\n========== SEARCH BY ID ==========\n";
    rf.searchByID(6);
    rf.searchByID(25);

    cout << "\n========== SEARCH BY PART OF A NAME ==========\n";
    rf.searchByText("ground");
    rf.searchByText("ar");
    rf.searchByText("xyz");

    cout << "\n========== SEARCH FOR A ROAD ==========\n";
    rf.searchRoad("Library", "CS Department");
    rf.searchRoad("Main Gate", "Hostel");
    rf.searchRoad("Library", "Gym");

    cout << "\n========== ROADS FROM A SEARCHED LOCATION ==========\n";
    rf.showConnections("Cafeteria");

    cout << "\n========== SHORTEST ROUTE BETWEEN SEARCHED LOCATIONS ==========\n";
    rf.shortestRoute("Main Gate", "Hostel");
    rf.shortestRoute("Parking", "Sports Ground");
    rf.shortestRoute("Main Gate", "Cinema");

    cout << "\n========== CLOSE A LOCATION, THEN SEARCH AGAIN ==========\n";
    rf.closeLocation("Mosque");
    rf.searchByName("Mosque");
    rf.shortestRoute("Cafeteria", "Mosque");
    return 0;
}
