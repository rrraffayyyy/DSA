/*
 * Lab Task 1 : Recursive Bubble Sort
 *
 * Idea : one bubble pass moves the largest element of the current range to
 *        its final place at the end. After that, the same problem is solved
 *        again for the first (n - 1) elements, which is the recursive step.
 *        The bubble pass itself is also written recursively (no loops).
 */
#include <iostream>
#include <utility>
using namespace std;

void printArray(const int a[], int n) {
    cout << "[ ";
    for (int i = 0; i < n; i++) cout << a[i] << ' ';
    cout << ']';
}

// One bubble pass written recursively.
// Compares a[i] with a[i+1], swaps if needed, then moves to the next pair.
// Returns the number of swaps made in this pass.
int bubblePass(int a[], int i, int n) {
    if (i >= n - 1) return 0;               // base case: end of the range
    int swapped = 0;
    if (a[i] > a[i + 1]) {
        swap(a[i], a[i + 1]);
        swapped = 1;
    }
    return swapped + bubblePass(a, i + 1, n);
}

// Recursive bubble sort on the first n elements
void bubbleSortRecursive(int a[], int n, int pass) {
    if (n <= 1) return;                     // base case: 0 or 1 element is sorted

    int swaps = bubblePass(a, 0, n);        // largest value of a[0..n-1] goes to a[n-1]

    cout << "  Pass " << pass << " : ";
    printArray(a, n);
    cout << "  swaps = " << swaps << '\n';

    if (swaps == 0) {                       // no swap means the array is sorted
        cout << "  No swap in this pass, so the array is already sorted.\n";
        return;
    }
    bubbleSortRecursive(a, n - 1, pass + 1);    // recursive call for n - 1
}

void runTest(const char* title, int a[], int n) {
    cout << "\n========== " << title << " ==========\n";
    cout << "  Before : ";
    printArray(a, n);
    cout << '\n';

    bubbleSortRecursive(a, n, 1);

    cout << "  After  : ";
    printArray(a, n);
    cout << '\n';
}

int main() {
    int a1[] = {64, 34, 25, 12, 22, 11, 90};
    int a2[] = {5, -2, 9, 5, 0, -7};
    int a3[] = {3, 8, 15, 21, 40};

    cout << "========== RECURSIVE BUBBLE SORT ==========\n";
    runTest("TEST 1 : RANDOM ARRAY", a1, 7);
    runTest("TEST 2 : NEGATIVE AND DUPLICATE VALUES", a2, 6);
    runTest("TEST 3 : ALREADY SORTED ARRAY", a3, 5);
    return 0;
}
