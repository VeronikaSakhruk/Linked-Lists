#include <iostream>
#include <string>
#include "SinglyLinkedList.h"
#include "DoublyLinkedList.h"

using namespace std;

int main() {
    try {
        cout << "=== Singly Linked List Test ===" << endl;
        SinglyLinkedList<int> sList;
        sList.push_back(10);
        sList.push_back(20);
        sList.push_front(5);
        sList.insert(1, 7);

        cout << "List: " << sList << " | Size: " << sList.size() << endl;
        cout << "Value at index 2: " << sList.at(2) << endl;

        sList.erase(1);
        sList.pop_front();
        cout << "After erase and pop_front: " << sList << endl;
        cout << "Index of 20: " << sList.index_of(20) << endl << endl;

        cout << "=== Doubly Linked List Test ===" << endl;
        DoublyLinkedList<string> dList;
        dList.push_back("World");
        dList.push_front("Hello");
        dList.insert(1, "C++");

        cout << "List: " << dList << " | Size: " << dList.size() << endl;

        dList.pop_back();
        cout << "After pop_back: " << dList << endl;

        cout << "Testing exception (invalid index):" << endl;
        dList.at(10);

    } catch (const out_of_range& e) {
        cerr << "Error caught: " << e.what() << endl;
    }

    return 0;
}
