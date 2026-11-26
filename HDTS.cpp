#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

struct Ticket {
    int id;
    string name;
    string title;
    int priority;
    string status;
};

struct Node {
    Ticket data;
    Node* next;
};

class LinkedList {
public:
    Node* head;
    Node* tail;

    LinkedList() {
        head = NULL;
        tail = NULL;
    }

    void add(Ticket t) {
        Node* n = new Node;
        n->data = t;
        n->next = NULL;
        if (head == NULL) {
            head = n;
            tail = n;
        } else {
            tail->next = n;
            tail = n;
        }
    }

    Node* find(int id) {
        Node* cur = head;
        while (cur != NULL) {
            if (cur->data.id == id) {
                return cur;
            }
            cur = cur->next;
        }
        return NULL;
    }

    bool remove(int id) {
        Node* cur = head;
        Node* prev = NULL;
        while (cur != NULL) {
            if (cur->data.id == id) {
                if (prev == NULL) {
                    head = cur->next;
                } else {
                    prev->next = cur->next;
                }
                if (cur == tail) {
                    tail = prev;
                }
                delete cur;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }
};

class Heap {
public:
    Node* arr[1000];
    int size;

    Heap() {
        size = 0;
    }

    bool isHigher(Node* a, Node* b) {
        if (a->data.priority != b->data.priority) {
            return a->data.priority > b->data.priority;
        }
        return a->data.id < b->data.id;
    }

    void clear() {
        size = 0;
    }

    bool isEmpty() {
        return size == 0;
    }

    void insert(Node* n) {
        if (size >= 1000) {
            return;
        }
        arr[size] = n;
        int i = size;
        size++;
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (isHigher(arr[i], arr[parent])) {
                Node* temp = arr[i];
                arr[i] = arr[parent];
                arr[parent] = temp;
                i = parent;
            } else {
                break;
            }
        }
    }

    Node* extractMax() {
        Node* top = arr[0];
        size--;
        arr[0] = arr[size];
        int i = 0;
        while (true) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int best = i;
            if (left < size && isHigher(arr[left], arr[best])) {
                best = left;
            }
            if (right < size && isHigher(arr[right], arr[best])) {
                best = right;
            }
            if (best == i) {
                break;
            }
            Node* temp = arr[i];
            arr[i] = arr[best];
            arr[best] = temp;
            i = best;
        }
        return top;
    }
};

struct TrieNode {
    TrieNode* child[26];
    vector<int> ids;

    TrieNode() {
        for (int i = 0; i < 26; i++) {
            child[i] = NULL;
        }
    }
};

class Trie {
public:
    TrieNode* root;

    Trie() {
        root = new TrieNode;
    }

    void destroy(TrieNode* node) {
        if (node == NULL) {
            return;
        }
        for (int i = 0; i < 26; i++) {
            destroy(node->child[i]);
        }
        delete node;
    }

    void clear() {
        destroy(root);
        root = new TrieNode;
    }

    void insert(string name, int id) {
        TrieNode* cur = root;
        for (int i = 0; i < name.size(); i++) {
            char c = tolower(name[i]);
            if (c < 'a' || c > 'z') {
                continue;
            }
            int index = c - 'a';
            if (cur->child[index] == NULL) {
                cur->child[index] = new TrieNode;
            }
            cur = cur->child[index];
            cur->ids.push_back(id);
        }
    }

    vector<int> search(string prefix) {
        vector<int> empty;
        TrieNode* cur = root;
        for (int i = 0; i < prefix.size(); i++) {
            char c = tolower(prefix[i]);
            if (c < 'a' || c > 'z') {
                continue;
            }
            int index = c - 'a';
            if (cur->child[index] == NULL) {
                return empty;
            }
            cur = cur->child[index];
        }
        return cur->ids;
    }
};

int nextId = 1;

int readInt(string msg, int low, int high) {
    int x;
    cout << msg;
    cin >> x;
    while (cin.fail() || x < low || x > high) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input, try again: ";
        cin >> x;
    }
    cin.ignore(1000, '\n');
    return x;
}

string readText(string msg) {
    string s;
    cout << msg;
    getline(cin, s);
    while (s == "") {
        cout << "Cannot be empty, try again: ";
        getline(cin, s);
    }
    for (int i = 0; i < s.size(); i++) {
        if (s[i] == '|') {
            s[i] = '-';
        }
    }
    return s;
}

void saveFile(LinkedList& list) {
    ofstream out("tickets.txt");
    Node* cur = list.head;
    while (cur != NULL) {
        out << cur->data.id << "|" << cur->data.name << "|"
            << cur->data.title << "|" << cur->data.priority << "|"
            << cur->data.status << endl;
        cur = cur->next;
    }
    out.close();
}

void loadFile(LinkedList& list) {
    ifstream in("tickets.txt");
    if (!in) {
        return;
    }
    Ticket t;
    while (in >> t.id) {
        in.ignore();
        getline(in, t.name, '|');
        getline(in, t.title, '|');
        in >> t.priority;
        in.ignore();
        getline(in, t.status);
        list.add(t);
        if (t.id >= nextId) {
            nextId = t.id + 1;
        }
    }
    in.close();
}

void rebuild(LinkedList& list, Heap& heap, Trie& trie) {
    heap.clear();
    trie.clear();
    Node* cur = list.head;
    while (cur != NULL) {
        trie.insert(cur->data.name, cur->data.id);
        if (cur->data.status == "Open") {
            heap.insert(cur);
        }
        cur = cur->next;
    }
}

void printHeader() {
    cout << left << setw(5) << "ID" << setw(15) << "Customer"
         << setw(28) << "Problem" << setw(10) << "Priority"
         << setw(8) << "Status" << endl;
    cout << "------------------------------------------------------------------" << endl;
}

void printTicket(Ticket t) {
    cout << left << setw(5) << t.id << setw(15) << t.name.substr(0, 14)
         << setw(28) << t.title.substr(0, 27) << setw(10) << t.priority
         << setw(8) << t.status << endl;
}

void printAll(LinkedList& list) {
    if (list.head == NULL) {
        cout << "No tickets yet." << endl;
        return;
    }
    printHeader();
    Node* cur = list.head;
    while (cur != NULL) {
        printTicket(cur->data);
        cur = cur->next;
    }
}

void addTicket(LinkedList& list, Heap& heap, Trie& trie) {
    Ticket t;
    t.id = nextId;
    nextId++;
    t.name = readText("Customer name: ");
    t.title = readText("Problem description: ");
    t.priority = readInt("Priority (1 = low, 5 = urgent): ", 1, 5);
    t.status = "Open";
    list.add(t);
    saveFile(list);
    rebuild(list, heap, trie);
    cout << "Ticket added with ID " << t.id << endl;
}

void editTicket(LinkedList& list, Heap& heap, Trie& trie) {
    int id = readInt("Enter ticket ID to edit: ", 1, 1000000);
    Node* n = list.find(id);
    if (n == NULL) {
        cout << "Ticket not found." << endl;
        return;
    }
    printHeader();
    printTicket(n->data);

    cout << "1. Customer name" << endl;
    cout << "2. Problem description" << endl;
    cout << "3. Priority" << endl;
    cout << "4. Status (Open/Closed)" << endl;
    int choice = readInt("What do you want to edit? ", 1, 4);

    if (choice == 1) {
        n->data.name = readText("New name: ");
    } else if (choice == 2) {
        n->data.title = readText("New description: ");
    } else if (choice == 3) {
        n->data.priority = readInt("New priority (1-5): ", 1, 5);
    } else {
        if (n->data.status == "Open") {
            n->data.status = "Closed";
        } else {
            n->data.status = "Open";
        }
    }

    saveFile(list);
    rebuild(list, heap, trie);
    cout << "Ticket updated." << endl;
}

void deleteTicket(LinkedList& list, Heap& heap, Trie& trie) {
    int id = readInt("Enter ticket ID to delete: ", 1, 1000000);
    if (list.remove(id)) {
        saveFile(list);
        rebuild(list, heap, trie);
        cout << "Ticket deleted." << endl;
    } else {
        cout << "Ticket not found." << endl;
    }
}

void searchTicket(LinkedList& list, Trie& trie) {
    cout << "1. Search by ID" << endl;
    cout << "2. Search by customer name (first letters)" << endl;
    int choice = readInt("Choose: ", 1, 2);

    if (choice == 1) {
        int id = readInt("Enter ID: ", 1, 1000000);
        Node* n = list.find(id);
        if (n == NULL) {
            cout << "Ticket not found." << endl;
        } else {
            printHeader();
            printTicket(n->data);
        }
    } else {
        string prefix = readText("Enter the first letters of the name: ");
        vector<int> ids = trie.search(prefix);
        if (ids.size() == 0) {
            cout << "No customers found." << endl;
            return;
        }
        printHeader();
        for (int i = 0; i < ids.size(); i++) {
            Node* n = list.find(ids[i]);
            if (n != NULL) {
                printTicket(n->data);
            }
        }
    }
}

void processNext(LinkedList& list, Heap& heap) {
    if (heap.isEmpty()) {
        cout << "No open tickets." << endl;
        return;
    }
    Node* n = heap.extractMax();
    n->data.status = "Closed";
    saveFile(list);
    cout << "Processing the most urgent ticket:" << endl;
    printHeader();
    printTicket(n->data);
    cout << "Ticket is now Closed." << endl;
}

void showMenu() {
    cout << endl;
    cout << "===== Help Desk Ticket System =====" << endl;
    cout << "1. Add ticket" << endl;
    cout << "2. Edit ticket" << endl;
    cout << "3. Delete ticket" << endl;
    cout << "4. Print all tickets" << endl;
    cout << "5. Search ticket" << endl;
    cout << "6. Process next ticket (highest priority)" << endl;
    cout << "0. Exit" << endl;
}

int main() {
    LinkedList list;
    Heap heap;
    Trie trie;

    loadFile(list);
    rebuild(list, heap, trie);

    int choice;
    do {
        showMenu();
        choice = readInt("Your choice: ", 0, 6);
        cout << endl;

        if (choice == 1) {
            addTicket(list, heap, trie);
        } else if (choice == 2) {
            editTicket(list, heap, trie);
        } else if (choice == 3) {
            deleteTicket(list, heap, trie);
        } else if (choice == 4) {
            printAll(list);
        } else if (choice == 5) {
            searchTicket(list, trie);
        } else if (choice == 6) {
            processNext(list, heap);
        }
    } while (choice != 0);

    saveFile(list);
    cout << "Goodbye!" << endl;
    return 0;
}