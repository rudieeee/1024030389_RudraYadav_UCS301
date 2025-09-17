#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

class LinkedList {
    Node* head;

public:
    LinkedList() { head = nullptr; }

    // (a) Insert at beginning
    void insertAtBeginning(int val) {
        Node* newNode = new Node{val, head};
        head = newNode;
    }

    // (b) Insert at end
    void insertAtEnd(int val) {
        Node* newNode = new Node{val, nullptr};
        if (!head) {
            head = newNode;
            return;
        }
        Node* temp = head;
        while (temp->next) temp = temp->next;
        temp->next = newNode;
    }

    // (c) Insert before/after a specific value
    void insertBefore(int key, int val) {
        if (!head) return;
        if (head->data == key) {
            insertAtBeginning(val);
            return;
        }
        Node* temp = head;
        while (temp->next && temp->next->data != key) temp = temp->next;
        if (temp->next) {
            Node* newNode = new Node{val, temp->next};
            temp->next = newNode;
        }
    }

    void insertAfter(int key, int val) {
        Node* temp = head;
        while (temp && temp->data != key) temp = temp->next;
        if (temp) {
            Node* newNode = new Node{val, temp->next};
            temp->next = newNode;
        }
    }

    // (d) Delete from beginning
    void deleteBeginning() {
        if (!head) return;
        Node* temp = head;
        head = head->next;
        delete temp;
    }

    // (e) Delete from end
    void deleteEnd() {
        if (!head) return;
        if (!head->next) {
            delete head;
            head = nullptr;
            return;
        }
        Node* temp = head;
        while (temp->next->next) temp = temp->next;
        delete temp->next;
        temp->next = nullptr;
    }

    // (f) Delete a specific node
    void deleteNode(int key) {
        if (!head) return;
        if (head->data == key) {
            deleteBeginning();
            return;
        }
        Node* temp = head;
        while (temp->next && temp->next->data != key) temp = temp->next;
        if (temp->next) {
            Node* delNode = temp->next;
            temp->next = temp->next->next;
            delete delNode;
        }
    }

    // (g) Search a node and display position
    void search(int key) {
        int pos = 1;
        Node* temp = head;
        while (temp) {
            if (temp->data == key) {
                cout << "Found " << key << " at position " << pos << endl;
                return;
            }
            temp = temp->next;
            pos++;
        }
        cout << key << " not found!\n";
    }

    // (h) Display list
    void display() {
        Node* temp = head;
        while (temp) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }
        cout << "NULL\n";
    }
};

int main() {
    LinkedList list;
    int choice, val, key;
    do {
        cout << "\n1.InsertBeg 2.InsertEnd 3.InsertBefore 4.InsertAfter\n";
        cout << "5.DelBeg 6.DelEnd 7.DeleteNode 8.Search 9.Display 10.Exit\n";
        cin >> choice;
        switch (choice) {
            case 1: cout << "Value: "; cin >> val; list.insertAtBeginning(val); break;
            case 2: cout << "Value: "; cin >> val; list.insertAtEnd(val); break;
            case 3: cout << "Key & Value: "; cin >> key >> val; list.insertBefore(key, val); break;
            case 4: cout << "Key & Value: "; cin >> key >> val; list.insertAfter(key, val); break;
            case 5: list.deleteBeginning(); break;
            case 6: list.deleteEnd(); break;
            case 7: cout << "Key: "; cin >> key; list.deleteNode(key); break;
            case 8: cout << "Key: "; cin >> key; list.search(key); break;
            case 9: list.display(); break;
        }
    } while (choice != 10);
    return 0;
}
