/*
 * Lab Task 1 : Deletion method for a hash table that uses chaining
 * Table      : Array of linked lists (separate chaining)
 * Key        : Location name (string)  ->  Value : location ID (int)
 * Methods    : insert, search, remove (deletion), display
 */
#include <iostream>
#include <string>
using namespace std;

// one node of a chain (singly linked list)
struct Node {
    string key;
    int value;
    Node* next;
    Node(string k, int v) : key(k), value(v), next(NULL) {}
};

class HashTable {
private:
    Node** table;      // array of head pointers
    int size;          // number of buckets
    int count;         // number of stored keys

    // simple polynomial hash function
    int hashFunction(const string& key) const {
        long long h = 0;
        for (size_t i = 0; i < key.length(); i++)
            h = (h * 31 + key[i]) % size;
        return (int)h;
    }

public:
    HashTable(int s) : size(s), count(0) {
        table = new Node*[size];
        for (int i = 0; i < size; i++)
            table[i] = NULL;
    }

    ~HashTable() {
        for (int i = 0; i < size; i++) {
            Node* cur = table[i];
            while (cur != NULL) {
                Node* temp = cur;
                cur = cur->next;
                delete temp;
            }
        }
        delete[] table;
    }

    // insert at the head of the chain (update value if key already exists)
    void insert(const string& key, int value) {
        int idx = hashFunction(key);
        for (Node* cur = table[idx]; cur != NULL; cur = cur->next) {
            if (cur->key == key) { cur->value = value; return; }
        }
        Node* n = new Node(key, value);
        n->next = table[idx];
        table[idx] = n;
        count++;
    }

    // returns the node, or NULL when the key is not present
    Node* search(const string& key) const {
        int idx = hashFunction(key);
        for (Node* cur = table[idx]; cur != NULL; cur = cur->next)
            if (cur->key == key) return cur;
        return NULL;
    }

    // ---------------- DELETION METHOD FOR CHAINING ----------------
    // returns true if the key was found and deleted, false otherwise
    bool remove(const string& key) {
        int idx = hashFunction(key);       // step 1: find the bucket
        Node* cur = table[idx];
        Node* prev = NULL;

        while (cur != NULL && cur->key != key) {   // step 2: walk the chain
            prev = cur;
            cur = cur->next;
        }

        if (cur == NULL)                   // key is not in the chain
            return false;

        if (prev == NULL)                  // case A: node is the head
            table[idx] = cur->next;
        else                               // case B: middle or last node
            prev->next = cur->next;

        delete cur;                        // step 3: free the memory
        count--;
        return true;
    }

    void display() const {
        for (int i = 0; i < size; i++) {
            cout << "  [" << i << "] ";
            Node* cur = table[i];
            if (cur == NULL) cout << "empty";
            while (cur != NULL) {
                cout << cur->key << "(" << cur->value << ")";
                if (cur->next != NULL) cout << " -> ";
                cur = cur->next;
            }
            cout << "\n";
        }
        cout << "  Total keys stored: " << count << "\n";
    }
};

void tryDelete(HashTable& ht, const string& key) {
    cout << "\nDeleting \"" << key << "\" ... ";
    if (ht.remove(key)) cout << "DELETED\n";
    else                cout << "NOT FOUND (nothing deleted)\n";
    ht.display();
}

int main() {
    HashTable ht(5);   // small table on purpose, so that chains form

    string places[] = {"Main Gate", "Library", "Cafeteria", "CS Department",
                       "Admin Block", "Mosque", "Hostel", "Sports Ground",
                       "Auditorium", "Parking"};
    for (int i = 0; i < 10; i++)
        ht.insert(places[i], i);

    cout << "========== HASH TABLE (CHAINING) BEFORE DELETION ==========\n";
    ht.display();

    cout << "\n========== DELETION TESTS ==========";
    tryDelete(ht, "Parking");         // head of a chain with 4 nodes
    tryDelete(ht, "CS Department");   // middle of a chain
    tryDelete(ht, "Main Gate");       // last node of a chain
    tryDelete(ht, "Hostel");          // only node of its chain (chain becomes empty)
    tryDelete(ht, "Parking");         // already deleted
    tryDelete(ht, "Swimming Pool");   // never inserted

    cout << "\n========== SEARCH AFTER DELETION ==========\n";
    string checks[] = {"Main Gate", "Sports Ground"};
    for (int i = 0; i < 2; i++) {
        Node* r = ht.search(checks[i]);
        cout << "  search(\"" << checks[i] << "\") -> ";
        if (r) cout << "found, ID = " << r->value << "\n";
        else   cout << "not found\n";
    }
    return 0;
}
