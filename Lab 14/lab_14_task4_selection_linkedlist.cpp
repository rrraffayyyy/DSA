/*
 * Lab Task 4 : Selection Sort for a singly Linked List
 *
 * Idea : for every position starting at the head, search the remaining
 *        (unsorted) part for the node with the smallest value and swap its
 *        value with the value of the current node. The sorted part grows by
 *        one node after every pass.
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

    // prints the list; a '|' separates the sorted part from the unsorted part
    void print(int sortedCount = -1) const {
        int index = 0;
        for (Node* p = head; p != NULL; p = p->next) {
            if (index == sortedCount) cout << "| ";
            cout << p->data << " -> ";
            index++;
        }
        cout << "NULL";
    }

    void selectionSort() {
        int pass = 0, comparisons = 0, swaps = 0;

        for (Node* i = head; i != NULL && i->next != NULL; i = i->next) {
            Node* minNode = i;                          // smallest node found so far

            for (Node* j = i->next; j != NULL; j = j->next) {
                comparisons++;
                if (j->data < minNode->data)
                    minNode = j;
            }

            int minValue = minNode->data;
            if (minNode != i) {                         // put the minimum in place
                swap(i->data, minNode->data);
                swaps++;
            }
            pass++;

            cout << "  Pass " << pass << " : min = " << minValue << "   ";
            print(pass);
            cout << '\n';
        }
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
    cout << "\n";

    list.selectionSort();

    cout << "  After  : ";
    list.print();
    cout << '\n';
}

int main() {
    int v1[] = {64, 34, 25, 12, 22, 11, 90};
    int v2[] = {50, 40, 30, 20, 10};

    cout << "========== SELECTION SORT ON A LINKED LIST ==========\n";
    runTest("TEST 1 : UNSORTED LIST", v1, 7);
    runTest("TEST 2 : REVERSE ORDER LIST", v2, 5);
    return 0;
}
