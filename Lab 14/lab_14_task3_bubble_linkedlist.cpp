/*
 * Lab Task 3 : Bubble Sort for a singly Linked List
 *
 * Idea : walk through the list comparing every node with the next node and
 *        swap the stored values when they are in the wrong order. After each
 *        pass the largest value of the unsorted part is at the end, so the
 *        next pass stops one node earlier ("end" pointer). If a pass makes
 *        no swap the list is sorted and the algorithm stops.
 */
#include <iostream>
#include <utility>
using namespace std;

struct Node {
    int   data;
    Node* next;
    Node(int d) : data(d), next(NULL) {}
};

class LinkedList {
private:
    Node* head;

public:
    LinkedList() : head(NULL) {}

    ~LinkedList() {                             // free all nodes
        while (head != NULL) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void append(int value) {                    // add a node at the end
        Node* n = new Node(value);
        if (head == NULL) { head = n; return; }
        Node* p = head;
        while (p->next != NULL) p = p->next;
        p->next = n;
    }

    void print() const {
        for (Node* p = head; p != NULL; p = p->next)
            cout << p->data << " -> ";
        cout << "NULL";
    }

    void bubbleSort() {
        if (head == NULL || head->next == NULL) return;

        Node* end = NULL;                       // nodes from 'end' onward are sorted
        bool swapped;
        int pass = 0, comparisons = 0, swaps = 0;

        do {
            swapped = false;
            int passSwaps = 0;
            Node* cur = head;

            while (cur->next != end) {
                comparisons++;
                if (cur->data > cur->next->data) {
                    swap(cur->data, cur->next->data);
                    swapped = true;
                    passSwaps++;
                    swaps++;
                }
                cur = cur->next;
            }
            end = cur;                          // last node of this pass is final
            pass++;

            cout << "  Pass " << pass << " : ";
            print();
            cout << "   (swaps = " << passSwaps << ")\n";
        } while (swapped);

        cout << "  Total comparisons = " << comparisons
             << ", total swaps = " << swaps << '\n';
    }
};

void runTest(const char* title, const int values[], int n) {
    LinkedList list;
    for (int i = 0; i < n; i++) list.append(values[i]);

    cout << "\n========== " << title << " ==========\n";
    cout << "  Before : ";
    list.print();
    cout << '\n';

    list.bubbleSort();

    cout << "  After  : ";
    list.print();
    cout << '\n';
}

int main() {
    int v1[] = {64, 34, 25, 12, 22, 11, 90};
    int v2[] = {5, 10, 15, 20, 25};

    cout << "========== BUBBLE SORT ON A LINKED LIST ==========\n";
    runTest("TEST 1 : UNSORTED LIST", v1, 7);
    runTest("TEST 2 : ALREADY SORTED LIST", v2, 5);
    return 0;
}
