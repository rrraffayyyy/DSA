/*
 * Lab Task 5 : Insertion Sort for a singly Linked List
 *
 * Idea : take the nodes of the original list one by one and insert each node
 *        at its correct place in a new sorted list by changing the 'next'
 *        links (no values are copied). Nodes with equal values keep their
 *        original order, so the sort is stable.
 */
#include <iostream>
using namespace std;

struct Node {
    int   data;
    Node* next;
    Node(int d) : data(d), next(NULL) {}
};

void printList(const Node* p) {
    for (; p != NULL; p = p->next)
        cout << p->data << " -> ";
    cout << "NULL";
}

class LinkedList {
private:
    Node* head;

public:
    LinkedList() : head(NULL) {}

    ~LinkedList() {
        while (head != NULL) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void append(int value) {
        Node* n = new Node(value);
        if (head == NULL) { head = n; return; }
        Node* p = head;
        while (p->next != NULL) p = p->next;
        p->next = n;
    }

    void print() const { printList(head); }

    void insertionSort() {
        Node* sorted = NULL;                    // head of the new sorted list
        Node* cur = head;                       // next node to be inserted
        int step = 0, comparisons = 0;

        while (cur != NULL) {
            Node* following = cur->next;        // remember the rest of the list
            int value = cur->data;

            if (sorted == NULL || value < sorted->data) {
                comparisons++;                  // insert at the front
                cur->next = sorted;
                sorted = cur;
            } else {
                Node* p = sorted;               // find the last node <= value
                comparisons++;
                while (p->next != NULL && p->next->data <= value) {
                    p = p->next;
                    comparisons++;
                }
                cur->next = p->next;            // link the node in
                p->next = cur;
            }

            step++;
            cur = following;

            cout << "  Step " << step << " : insert " << value << '\n';
            cout << "     sorted    : ";
            printList(sorted);
            cout << "\n     remaining : ";
            printList(cur);
            cout << '\n';
        }
        head = sorted;
        cout << "  Total comparisons = " << comparisons << '\n';
    }
};

void runTest(const char* title, const int values[], int n) {
    LinkedList list;
    for (int i = 0; i < n; i++) list.append(values[i]);

    cout << "\n========== " << title << " ==========\n";
    cout << "  Before : ";
    list.print();
    cout << '\n';

    list.insertionSort();

    cout << "  After  : ";
    list.print();
    cout << '\n';
}

int main() {
    int v1[] = {64, 34, 25, 12, 22, 11, 90};
    int v2[] = {29, 10, 14, 29, 10};

    cout << "========== INSERTION SORT ON A LINKED LIST ==========\n";
    runTest("TEST 1 : UNSORTED LIST", v1, 7);
    runTest("TEST 2 : LIST WITH DUPLICATE VALUES", v2, 5);
    return 0;
}
