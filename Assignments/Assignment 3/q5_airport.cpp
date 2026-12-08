/*
 * Question 5 : Airport Landing Management System (Min Heap / Priority Queue)
 *
 * Ten planes (A - J) must land on ONE runway.
 *   - "Arrival" is the number of minutes a plane still needs to REACH the
 *     airport, so it can not land earlier than that.
 *   - A landing takes exactly 1 minute and no other plane can land in that
 *     minute. A plane must NOT circle around for long: it lands at its own
 *     arrival minute, and is delayed only until the runway is free.
 *   - When several planes are waiting for the runway at the same moment, the
 *     Min Heap decides which one lands first. Three criteria are tested:
 *        1) FUEL        : least remaining fuel lands first
 *        2) TIME        : least arrival time lands first
 *        3) PASSENGERS  : fewest passengers lands first
 *
 * Landing rule : at every minute the runway is free, deleteMin() gives the
 *                waiting plane with the highest priority.
 *                Delay = landing minute - arrival minute.
 */
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
using namespace std;

enum Criterion { FUEL, TIME, PASSENGERS };

// ------------------------------------------------------------------
// Plane structure
// ------------------------------------------------------------------
struct Plane {
    char name;          // A to J
    int  fuel;          // remaining fuel in litres
    int  arrival;       // minutes needed to reach the airport
    int  passengers;    // number of passengers on board
};

// value that the heap compares for the chosen criterion
int keyOf(const Plane& p, Criterion c) {
    if (c == FUEL)  return p.fuel;
    if (c == TIME)  return p.arrival;
    return p.passengers;
}

// ------------------------------------------------------------------
// Swapping priority : true when plane a must be placed ABOVE plane b.
// Ties are broken by earlier arrival time, then by plane name.
// ------------------------------------------------------------------
bool hasHigherPriority(const Plane& a, const Plane& b, Criterion c) {
    int ka = keyOf(a, c), kb = keyOf(b, c);
    if (ka != kb)              return ka < kb;
    if (a.arrival != b.arrival) return a.arrival < b.arrival;
    return a.name < b.name;
}

string unitOf(Criterion c) {
    if (c == FUEL) return " L";
    if (c == TIME) return " min";
    return " pax";
}

string criterionName(Criterion c) {
    if (c == FUEL) return "FUEL PRIORITY (least fuel first)";
    if (c == TIME) return "TIME PRIORITY (earliest arrival first)";
    return "PASSENGER PRIORITY (fewest passengers first)";
}

// ------------------------------------------------------------------
// Min heap stored in an array :  parent(i) = (i-1)/2
//                                children   = 2i+1 , 2i+2
// ------------------------------------------------------------------
class MinHeap {
private:
    vector<Plane> h;
    Criterion crit;

    void heapifyUp(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (hasHigherPriority(h[i], h[parent], crit)) {
                swap(h[i], h[parent]);
                i = parent;
            } else break;
        }
    }

    void heapifyDown(int i) {
        int n = (int)h.size();
        while (true) {
            int l = 2 * i + 1, r = 2 * i + 2, best = i;
            if (l < n && hasHigherPriority(h[l], h[best], crit)) best = l;
            if (r < n && hasHigherPriority(h[r], h[best], crit)) best = r;
            if (best == i) break;
            swap(h[i], h[best]);
            i = best;
        }
    }

    string label(const Plane& p) const {
        return string(1, p.name) + " (" + to_string(keyOf(p, crit))
               + unitOf(crit) + ")";
    }

    void printNode(int i, const string& prefix, bool isLast, bool isRoot) const {
        int n = (int)h.size();
        cout << "  " << prefix;
        if (!isRoot) cout << (isLast ? "└── " : "├── ");
        cout << label(h[i]) << '\n';

        string childPrefix = prefix + (isRoot ? "" : (isLast ? "    " : "│   "));
        int l = 2 * i + 1, r = 2 * i + 2;
        if (l < n) printNode(l, childPrefix, r >= n, false);
        if (r < n) printNode(r, childPrefix, true, false);
    }

public:
    MinHeap(Criterion c) : crit(c) {}

    bool empty() const { return h.empty(); }

    void insert(const Plane& p) {
        h.push_back(p);
        heapifyUp((int)h.size() - 1);
    }

    Plane deleteMin() {                       // removes highest-priority plane
        Plane top = h[0];
        h[0] = h.back();
        h.pop_back();
        if (!h.empty()) heapifyDown(0);
        return top;
    }

    void printArray() const {
        cout << "  Array : [ ";
        for (size_t i = 0; i < h.size(); i++)
            cout << h[i].name << (i + 1 < h.size() ? ", " : " ");
        cout << "]\n";
    }

    void printTree() const {
        if (h.empty()) { cout << "  (heap is empty)\n"; return; }
        printNode(0, "", true, true);
    }
};

// ------------------------------------------------------------------
// Landing simulation (minute by minute)
// A plane enters the heap when it reaches the airport. Whenever the runway
// is free, deleteMin() chooses the waiting plane with the highest priority.
// ------------------------------------------------------------------
struct Result {
    string sequence;
    int totalDelay;
    int maxDelay;
    char maxPlane;
};

bool byArrival(const Plane& a, const Plane& b) { return a.arrival < b.arrival; }

Result schedule(Criterion c, vector<Plane> planes) {
    sort(planes.begin(), planes.end(), byArrival);
    int n = (int)planes.size();

    Result res;
    res.totalDelay = 0; res.maxDelay = 0; res.maxPlane = '-';

    cout << "  " << left << setw(7) << "Order" << setw(7) << "Plane"
         << setw(7) << "Fuel" << setw(6) << "Pax" << setw(9) << "Arrival"
         << setw(9) << "Lands" << setw(7) << "Delay" << "Status\n";
    cout << "  " << string(62, '-') << '\n';

    MinHeap waiting(c);
    int clock = 0, next = 0, done = 0;
    while (done < n) {
        // runway idle and nobody waiting: jump to the next arrival
        if (waiting.empty() && next < n && planes[next].arrival > clock)
            clock = planes[next].arrival;

        // every plane that has reached the airport joins the heap
        while (next < n && planes[next].arrival <= clock)
            waiting.insert(planes[next++]);

        Plane p = waiting.deleteMin();              // highest priority lands
        int delay = clock - p.arrival;              // minutes it had to wait
        done++;

        cout << "  " << left << setw(7) << done << setw(7) << p.name
             << setw(7) << p.fuel << setw(6) << p.passengers
             << setw(9) << p.arrival << setw(9) << clock
             << setw(7) << delay
             << (delay == 0 ? "on time" : "delayed") << '\n';

        res.sequence += p.name;
        if (done < n) res.sequence += "-";
        res.totalDelay += delay;
        if (delay > res.maxDelay) { res.maxDelay = delay; res.maxPlane = p.name; }

        clock += 1;                                 // landing takes 1 minute
    }
    return res;
}

// ------------------------------------------------------------------
// Heap demonstration for one criterion
// ------------------------------------------------------------------
Result runCriterion(Criterion c, const vector<Plane>& planes) {
    MinHeap heap(c);
    for (size_t i = 0; i < planes.size(); i++)
        heap.insert(planes[i]);

    cout << "\n========== " << criterionName(c) << " ==========\n";
    cout << "\n  Min heap after inserting all planes:\n";
    heap.printArray();
    heap.printTree();

    MinHeap copy = heap;                          // demonstrate one deleteMin()
    Plane first = copy.deleteMin();
    cout << "\n  After deleteMin() -> plane " << first.name
         << " has the highest priority and is removed:\n";
    copy.printTree();

    cout << "\n  Landing schedule (1 minute per landing):\n";
    return schedule(c, planes);
}

void printInput(const vector<Plane>& planes) {
    cout << "  " << left << setw(8) << "Plane" << setw(12) << "Fuel (L)"
         << setw(14) << "Arrival (min)" << "Passengers\n";
    cout << "  " << string(44, '-') << '\n';
    for (size_t i = 0; i < planes.size(); i++)
        cout << "  " << left << setw(8) << planes[i].name
             << setw(12) << planes[i].fuel << setw(14) << planes[i].arrival
             << planes[i].passengers << '\n';
}

int main() {
    const char name[10]   = {'A','B','C','D','E','F','G','H','I','J'};
    const int  fuel[10]   = {37, 105, 41, 87, 313, 76, 225, 198, 76, 115};
    const int  arrive[10] = {4, 5, 11, 17, 210, 187, 81, 77, 65, 58};
    const int  pax[10]    = {140, 243, 337, 342, 132, 194, 295, 360, 331, 305};

    vector<Plane> planes;
    for (int i = 0; i < 10; i++) {
        Plane p = { name[i], fuel[i], arrive[i], pax[i] };
        planes.push_back(p);
    }

    cout << "========== AIRPORT LANDING MANAGEMENT SYSTEM ==========\n\n";
    printInput(planes);

    Result r1 = runCriterion(FUEL, planes);
    Result r2 = runCriterion(TIME, planes);
    Result r3 = runCriterion(PASSENGERS, planes);

    cout << "\n========== COMPARISON OF THE THREE CRITERIA ==========\n";
    cout << "  " << left << setw(13) << "Criterion" << setw(8) << "Total"
         << setw(9) << "Average" << setw(14) << "Longest" << "Landing order\n";
    cout << "  " << string(72, '-') << '\n';

    const char* names[3] = { "Fuel", "Time", "Passengers" };
    Result all[3] = { r1, r2, r3 };
    for (int i = 0; i < 3; i++) {
        cout << "  " << left << setw(13) << names[i]
             << setw(8) << all[i].totalDelay
             << setw(9) << fixed << setprecision(1) << all[i].totalDelay / 10.0
             << setw(14) << (to_string(all[i].maxDelay) + " (" + all[i].maxPlane + ")")
             << all[i].sequence << '\n';
    }
    cout << "  (delays are in minutes)\n";

    return 0;
}
