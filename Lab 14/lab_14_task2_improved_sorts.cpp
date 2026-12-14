/*
 * Lab Task 2 : Improve the given sorting algorithms for better time
 *
 * Basic version                   Improved version
 * ------------------------------  -----------------------------------------
 * 1) Bubble sort                  Stops early and shrinks the range to the
 *                                 position of the last swap
 * 2) Selection sort               Double-ended: finds min AND max in one scan
 *                                 (half the passes, swaps only when needed)
 * 3) Insertion sort               Binary search finds the insert position
 *                                 (O(log n) comparisons per element)
 * 4) Merge sort                   Insertion sort for small parts, skips the
 *                                 merge when already ordered, one shared buffer
 *
 * Every pair is tested on three inputs and compared by the number of
 * comparisons and by the running time.
 */
#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>
#include <string>
#include <algorithm>
using namespace std;

typedef vector<int> Arr;
long long cmpCount = 0;                         // counts element comparisons

// ---------------------------------------------------------------- BUBBLE
void bubbleBasic(Arr& a) {
    int n = (int)a.size();
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++) {
            cmpCount++;
            if (a[j] > a[j + 1]) swap(a[j], a[j + 1]);
        }
}

void bubbleImproved(Arr& a) {
    int n = (int)a.size();
    while (n > 1) {
        int lastSwap = 0;                       // position of the last swap
        for (int j = 1; j < n; j++) {
            cmpCount++;
            if (a[j - 1] > a[j]) {
                swap(a[j - 1], a[j]);
                lastSwap = j;
            }
        }
        n = lastSwap;                           // everything after it is sorted
    }                                           // lastSwap = 0 -> no swap -> stop
}

// ------------------------------------------------------------- SELECTION
void selectionBasic(Arr& a) {
    int n = (int)a.size();
    for (int i = 0; i < n - 1; i++) {
        int m = i;
        for (int j = i + 1; j < n; j++) {
            cmpCount++;
            if (a[j] < a[m]) m = j;
        }
        swap(a[i], a[m]);
    }
}

void selectionImproved(Arr& a) {
    int lo = 0, hi = (int)a.size() - 1;
    while (lo < hi) {
        int mn = lo, mx = lo;
        for (int j = lo + 1; j <= hi; j++) {    // one scan finds min and max
            cmpCount++;
            if (a[j] < a[mn]) mn = j;
            else {
                cmpCount++;
                if (a[j] > a[mx]) mx = j;
            }
        }
        if (mn != lo) swap(a[lo], a[mn]);
        if (mx == lo) mx = mn;                  // max was moved by the first swap
        if (mx != hi) swap(a[hi], a[mx]);
        lo++;
        hi--;
    }
}

// ------------------------------------------------------------- INSERTION
void insertionBasic(Arr& a) {
    int n = (int)a.size();
    for (int i = 1; i < n; i++) {
        int key = a[i], j = i - 1;
        while (j >= 0) {
            cmpCount++;
            if (a[j] > key) { a[j + 1] = a[j]; j--; }
            else break;
        }
        a[j + 1] = key;
    }
}

void insertionBinary(Arr& a) {
    int n = (int)a.size();
    for (int i = 1; i < n; i++) {
        int key = a[i];
        cmpCount++;
        if (a[i - 1] <= key) continue;          // already in place (sorted input)
        int lo = 0, hi = i - 1;                 // binary search for the position
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            cmpCount++;
            if (key < a[mid]) hi = mid;
            else lo = mid + 1;
        }
        for (int j = i; j > lo; j--) a[j] = a[j - 1];   // shift right
        a[lo] = key;
    }
}

// ----------------------------------------------------------------- MERGE
void mergeBasic(Arr& a, int lo, int hi) {
    if (lo >= hi) return;
    int mid = (lo + hi) / 2;
    mergeBasic(a, lo, mid);
    mergeBasic(a, mid + 1, hi);

    Arr tmp;                                    // new temp array in every merge
    int i = lo, j = mid + 1;
    while (i <= mid && j <= hi) {
        cmpCount++;
        if (a[i] <= a[j]) tmp.push_back(a[i++]);
        else tmp.push_back(a[j++]);
    }
    while (i <= mid) tmp.push_back(a[i++]);
    while (j <= hi)  tmp.push_back(a[j++]);
    for (int k = 0; k < (int)tmp.size(); k++) a[lo + k] = tmp[k];
}
void mergeSortBasic(Arr& a) { mergeBasic(a, 0, (int)a.size() - 1); }

void insertionRange(Arr& a, int lo, int hi) {   // used for small sub-arrays
    for (int i = lo + 1; i <= hi; i++) {
        int key = a[i], j = i - 1;
        while (j >= lo) {
            cmpCount++;
            if (a[j] > key) { a[j + 1] = a[j]; j--; }
            else break;
        }
        a[j + 1] = key;
    }
}

void mergeBetter(Arr& a, Arr& buf, int lo, int hi) {
    if (hi - lo + 1 <= 16) {                    // small part: insertion sort
        insertionRange(a, lo, hi);
        return;
    }
    int mid = (lo + hi) / 2;
    mergeBetter(a, buf, lo, mid);
    mergeBetter(a, buf, mid + 1, hi);

    cmpCount++;
    if (a[mid] <= a[mid + 1]) return;           // halves already in order

    int i = lo, j = mid + 1, k = lo;            // merge using the shared buffer
    while (i <= mid && j <= hi) {
        cmpCount++;
        buf[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];
    }
    while (i <= mid) buf[k++] = a[i++];
    while (j <= hi)  buf[k++] = a[j++];
    for (k = lo; k <= hi; k++) a[k] = buf[k];
}
void mergeSortImproved(Arr& a) {
    Arr buf(a.size());
    mergeBetter(a, buf, 0, (int)a.size() - 1);
}

// ------------------------------------------------------------ TEST DATA
unsigned int seed = 12345;
int nextRand() {                                // simple repeatable generator
    seed = seed * 1103515245u + 12345u;
    return (int)((seed >> 16) & 0x7fff);
}

Arr makeData(int kind, int n) {
    Arr a(n);
    for (int i = 0; i < n; i++) {
        if (kind == 0) a[i] = nextRand() % 10000;       // random
        else if (kind == 1) a[i] = n - i;               // reversed
        else a[i] = i + 1;                              // nearly sorted
    }
    if (kind == 2)
        for (int i = 0; i + 1 < n; i += 40) swap(a[i], a[i + 1]);
    return a;
}

typedef void (*SortFn)(Arr&);

void compare(const string& title, SortFn basic, SortFn improved, int n) {
    const char* names[3] = { "Random", "Reversed", "Nearly sorted" };
    cout << "\n========== " << title << " (n = " << n << ") ==========\n";
    cout << "  " << left << setw(15) << "Input" << setw(11) << "Cmp basic"
         << setw(11) << "Cmp new" << setw(11) << "ms basic"
         << setw(10) << "ms new" << "Sorted\n";
    cout << "  " << string(66, '-') << '\n';

    for (int kind = 0; kind < 3; kind++) {
        Arr data = makeData(kind, n);

        Arr x = data;
        cmpCount = 0;
        chrono::steady_clock::time_point t1 = chrono::steady_clock::now();
        basic(x);
        chrono::steady_clock::time_point t2 = chrono::steady_clock::now();
        long long c1 = cmpCount;
        double ms1 = chrono::duration<double, milli>(t2 - t1).count();
        bool ok1 = is_sorted(x.begin(), x.end());

        Arr y = data;
        cmpCount = 0;
        t1 = chrono::steady_clock::now();
        improved(y);
        t2 = chrono::steady_clock::now();
        long long c2 = cmpCount;
        double ms2 = chrono::duration<double, milli>(t2 - t1).count();
        bool ok2 = is_sorted(y.begin(), y.end());

        cout << "  " << left << setw(15) << names[kind] << setw(11) << c1
             << setw(11) << c2 << fixed << setprecision(2)
             << setw(11) << ms1 << setw(10) << ms2
             << ((ok1 && ok2 && x == y) ? "OK" : "ERROR") << '\n';
    }
}

int main() {
    const int N = 3000;
    cout << "========== IMPROVED SORTING ALGORITHMS ==========\n";
    cout << "  Cmp = number of comparisons, ms = running time\n";
    compare("1) BUBBLE SORT : basic vs improved", bubbleBasic, bubbleImproved, N);
    compare("2) SELECTION SORT : basic vs double-ended", selectionBasic, selectionImproved, N);
    compare("3) INSERTION SORT : basic vs binary", insertionBasic, insertionBinary, N);
    compare("4) MERGE SORT : basic vs improved", mergeSortBasic, mergeSortImproved, N);
    return 0;
}
