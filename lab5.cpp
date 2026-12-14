#include <iostream>
#include <string>
using namespace std;

struct Node {
    int value;          // value of the node
    string key;         // unique key (never repeats in the list)
    Node* next;         // pointer to the next node
};

struct List {
    Node* head;         // pointer to the first node
};

// Read an integer: the input is repeated until it is correct (returns 0 at the end of input)
int readInt(const string& prompt) {
    int x;
    cout << prompt;
    while (!(cin >> x)) {
        if (cin.eof()) return 0;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Wrong input, enter an integer: ";
    }
    return x;
}

// Check whether the key is already used in the list
bool keyExists(List* L, const string& key) {
    Node* cur = L->head;
    while (cur != nullptr && cur->key != key)
        cur = cur->next;
    return cur != nullptr;
}

// Create a list of n elements (entered from the keyboard, keys are unique)
List* createList(int n) {
    List* L = new List;
    L->head = nullptr;
    Node* tail = nullptr;
    for (int i = 1; i <= n; i++) {
        Node* p = new Node;
        p->value = readInt("Element " + to_string(i) + " value: ");
        cout << "Element " << i << " key: ";
        cin >> p->key;
        while (keyExists(L, p->key) && cin) {
            cout << "This key already exists, enter another key: ";
            cin >> p->key;
        }
        p->next = nullptr;
        if (L->head == nullptr) L->head = p;
        else tail->next = p;
        tail = p;
    }
    return L;
}

// Add an element by position (numbering from 1)
bool addByPosition(List* L, int pos, int val, const string& key) {
    if (pos < 1 || keyExists(L, key)) return false;
    Node* p = new Node;
    p->value = val;
    p->key = key;
    if (pos == 1) {
        p->next = L->head;
        L->head = p;
        return true;
    }
    Node* cur = L->head;
    for (int i = 1; i < pos - 1 && cur != nullptr; i++)
        cur = cur->next;
    if (cur == nullptr) {
        delete p;
        return false;
    }
    p->next = cur->next;
    cur->next = p;
    return true;
}

// Add a new element before the element with the key target
bool addBefore(List* L, const string& target, int val, const string& key) {
    if (L->head == nullptr || keyExists(L, key)) return false;
    Node* p = new Node;
    p->value = val;
    p->key = key;
    if (L->head->key == target) {
        p->next = L->head;
        L->head = p;
        return true;
    }
    Node* cur = L->head;
    while (cur->next != nullptr && cur->next->key != target)
        cur = cur->next;
    if (cur->next == nullptr) {
        delete p;
        return false;
    }
    p->next = cur->next;
    cur->next = p;
    return true;
}

// Add a new element after the element with the key target
bool addAfter(List* L, const string& target, int val, const string& key) {
    if (keyExists(L, key)) return false;
    Node* cur = L->head;
    while (cur != nullptr && cur->key != target)
        cur = cur->next;
    if (cur == nullptr) return false;
    Node* p = new Node;
    p->value = val;
    p->key = key;
    p->next = cur->next;
    cur->next = p;
    return true;
}

// Remove an element by position
bool removeByPosition(List* L, int pos) {
    if (pos < 1 || L->head == nullptr) return false;
    Node* del;
    if (pos == 1) {
        del = L->head;
        L->head = del->next;
        delete del;
        return true;
    }
    Node* cur = L->head;
    for (int i = 1; i < pos - 1 && cur->next != nullptr; i++)
        cur = cur->next;
    if (cur->next == nullptr) return false;
    del = cur->next;
    cur->next = del->next;
    delete del;
    return true;
}

// Remove the element standing before the element with the key target
bool removeBefore(List* L, const string& target) {
    if (L->head == nullptr || L->head->next == nullptr) return false;
    if (L->head->next->key == target) {
        Node* del = L->head;
        L->head = del->next;
        delete del;
        return true;
    }
    Node* prev = L->head;
    while (prev->next->next != nullptr && prev->next->next->key != target)
        prev = prev->next;
    if (prev->next->next == nullptr) return false;
    Node* del = prev->next;
    prev->next = del->next;
    delete del;
    return true;
}

// Remove the element standing after the element with the key target
bool removeAfter(List* L, const string& target) {
    Node* cur = L->head;
    while (cur != nullptr && cur->key != target)
        cur = cur->next;
    if (cur == nullptr || cur->next == nullptr) return false;
    Node* del = cur->next;
    cur->next = del->next;
    delete del;
    return true;
}

// Find an element by key (returns a pointer or nullptr)
Node* findByKey(List* L, const string& key) {
    Node* cur = L->head;
    while (cur != nullptr && cur->key != key)
        cur = cur->next;
    return cur;
}

// Find all elements with the value val: prints the positions and keys of all of them,
// returns the number of found elements (0 if there are none)
int findPositions(List* L, int val) {
    Node* cur = L->head;
    int pos = 1, count = 0;
    while (cur != nullptr) {
        if (cur->value == val) {
            cout << "Position " << pos << ", key " << cur->key << endl;
            count++;
        }
        cur = cur->next;
        pos++;
    }
    return count;
}

// Sort the list by value in ascending order (insertion sort):
// the nodes are taken one by one from the list and inserted into the right place of a new sorted list
void sortList(List* L) {
    Node* sorted = nullptr;                 // the sorted part
    while (L->head != nullptr) {
        Node* cur = L->head;                // take the first node
        L->head = cur->next;
        if (sorted == nullptr || cur->value < sorted->value) {
            cur->next = sorted;             // insert at the beginning
            sorted = cur;
        } else {
            Node* s = sorted;               // find the place for cur
            while (s->next != nullptr && s->next->value <= cur->value)
                s = s->next;
            cur->next = s->next;            // insert after s
            s->next = cur;
        }
    }
    L->head = sorted;
}

// Print the list
void printList(List* L) {
    if (L->head == nullptr) {
        cout << "The list is empty" << endl;
        return;
    }
    for (Node* cur = L->head; cur != nullptr; cur = cur->next)
        cout << cur->value << "[" << cur->key << "] -> ";
    cout << "NULL" << endl;
}

// Clear the list (nodes are deleted, the list stays empty)
void clearList(List* L) {
    while (L->head != nullptr) {
        Node* del = L->head;
        L->head = del->next;
        delete del;
    }
}

// Destroy the list (clear it and free the list itself)
void destroyList(List*& L) {
    clearList(L);
    delete L;
    L = nullptr;
}

void report(bool ok) {
    cout << (ok ? "Done" : "Operation is impossible (wrong position, element not found, or the key already exists)") << endl;
}

int main() {
    List* L = nullptr;
    int choice, a, b;
    string k, t;
    do {
        cout << "\n=== Singly linked list ===\n"
                "1 - create list\n2 - add by position\n"
                "3 - add before key\n4 - add after key\n"
                "5 - remove by position\n6 - remove before key\n"
                "7 - remove after key\n8 - find element by key\n"
                "9 - find positions by value\n10 - print list\n"
                "11 - clear list\n12 - destroy list\n13 - sort list (ascending)\n0 - exit program\n";
        choice = readInt("Enter a number: ");
        if (((choice >= 2 && choice <= 11) || choice == 13) && L == nullptr) {
            cout << "Create a list first (item 1)" << endl;
            continue;
        }
        switch (choice) {
        case 1:
            if (L != nullptr) destroyList(L);
            a = readInt("Number of elements: ");
            L = createList(a);
            break;
        case 2:
            a = readInt("Position: "); b = readInt("New value: ");
            cout << "New key: "; cin >> k;
            report(addByPosition(L, a, b, k)); break;
        case 3:
            cout << "Key of the element: "; cin >> t;
            b = readInt("New value: ");
            cout << "New key: "; cin >> k;
            report(addBefore(L, t, b, k)); break;
        case 4:
            cout << "Key of the element: "; cin >> t;
            b = readInt("New value: ");
            cout << "New key: "; cin >> k;
            report(addAfter(L, t, b, k)); break;
        case 5:
            a = readInt("Position: ");
            report(removeByPosition(L, a)); break;
        case 6:
            cout << "Key of the element: "; cin >> t;
            report(removeBefore(L, t)); break;
        case 7:
            cout << "Key of the element: "; cin >> t;
            report(removeAfter(L, t)); break;
        case 8: {
            cout << "Key: "; cin >> k;
            Node* p = findByKey(L, k);
            if (p != nullptr) cout << "Element found, value = " << p->value << endl;
            else cout << "Element not found" << endl;
            break;
        }
        case 9:
            a = readInt("Value: ");
            b = findPositions(L, a);
            if (b == 0) cout << "Element not found" << endl;
            else cout << "Found elements: " << b << endl;
            break;
        case 10: printList(L); break;
        case 11: clearList(L); cout << "The list is cleared" << endl; break;
        case 12:
            if (L != nullptr) { destroyList(L); cout << "The list is destroyed" << endl; }
            break;
        case 13:
            sortList(L);
            cout << "The list is sorted" << endl;
            break;
        }
    } while (choice != 0);
    if (L != nullptr) destroyList(L);
    return 0;
}
