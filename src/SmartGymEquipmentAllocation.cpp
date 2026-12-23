#include <iostream>
#include <windows.h>
#include <psapi.h>
#include <chrono>
#include <iomanip>
#include <cstdlib>
#include <fstream>
#include <algorithm>
#include <random>
#include <string>
using namespace std;

struct Equipment {
    int id;
    int branch;
    int type;
    int member;
};
class LinkedList {
private:

    struct Node {
        Equipment data;
        Node* next;
    };

    Node* head;
    Node* tail;
    int count;

public:

    LinkedList() {
        head = NULL;
        tail = NULL;
        count = 0;
    }

    void insert(Equipment e) {

        Node* newNode = new Node;

        newNode->data = e;
        newNode->next = NULL;

        if (head == NULL) {
            head = newNode;
            tail = newNode;
        }
        else {
            tail->next = newNode;
            tail = newNode;
        }

        count++;
    }

    Equipment* search(int id) {

        Node* temp = head;

        while (temp != NULL) {

            if (temp->data.id == id) {
                return &temp->data;
            }

            temp = temp->next;
        }

        return NULL;
    }

    int size() {
        return count;
    }

    size_t memoryUsage() {
        return sizeof(*this) + count * sizeof(Node);
    }

    ~LinkedList() {

        while (head != NULL) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
};
class SortedArray {

private:

    Equipment* arr;
    int count;
    int capacity;

    void mergeSort(int left, int right, Equipment* temp) {

        if (left >= right)
            return;

        int mid = (left + right) / 2;

        mergeSort(left, mid, temp);
        mergeSort(mid + 1, right, temp);

        int i = left;
        int j = mid + 1;
        int k = left;

        while (i <= mid && j <= right) {

            if (arr[i].id < arr[j].id)
                temp[k++] = arr[i++];
            else
                temp[k++] = arr[j++];
        }

        while (i <= mid)
            temp[k++] = arr[i++];

        while (j <= right)
            temp[k++] = arr[j++];

        for (int x = left; x <= right; x++) {
            arr[x] = temp[x];
        }
    }

public:

    SortedArray(int n) {
        capacity = n;
        count = 0;
        arr = new Equipment[n];
    }

    // Insert records
    void insert(Equipment e) {

        if (count < capacity) {
            arr[count] = e;
            count++;
        }
    }

    // Sort equipment records
    void sortRecords() {

        Equipment* temp = new Equipment[count];

        mergeSort(0, count - 1, temp);

        delete[] temp;
    }

    // Binary Search
    Equipment* search(int id) {

        int low = 0;
        int high = count - 1;

        while (low <= high) {

            int mid = (low + high) / 2;

            if (arr[mid].id == id)
                return &arr[mid];

            else if (arr[mid].id < id)
                low = mid + 1;

            else
                high = mid - 1;
        }

        return NULL;
    }

    int size() {
        return count;
    }

    size_t memoryUsage() {
        return sizeof(*this)
               + capacity * sizeof(Equipment);
    }

    ~SortedArray() {
        delete[] arr;
    }
};
class AVLTree {

private:

    struct Node {
        Equipment data;
        Node* left;
        Node* right;
        int height;
    };

    Node* root;
    int count;

    int height(Node* node) {

        if (node == NULL)
            return 0;

        return node->height;
    }

    int balanceFactor(Node* node) {

        if (node == NULL)
            return 0;

        return height(node->left) - height(node->right);
    }

    // Right Rotation
    Node* rightRotate(Node* y) {

        Node* x = y->left;
        Node* t = x->right;

        x->right = y;
        y->left = t;

        y->height = 1 + max(height(y->left),
                            height(y->right));

        x->height = 1 + max(height(x->left),
                            height(x->right));

        return x;
    }

    // Left Rotation
    Node* leftRotate(Node* x) {

        Node* y = x->right;
        Node* t = y->left;

        y->left = x;
        x->right = t;

        x->height = 1 + max(height(x->left),
                            height(x->right));

        y->height = 1 + max(height(y->left),
                            height(y->right));

        return y;
    }

    // Insert and balance
    Node* insertNode(Node* node, Equipment e) {

        if (node == NULL) {

            Node* newNode = new Node;

            newNode->data = e;
            newNode->left = NULL;
            newNode->right = NULL;
            newNode->height = 1;

            count++;

            return newNode;
        }

        if (e.id < node->data.id)
            node->left = insertNode(node->left, e);

        else if (e.id > node->data.id)
            node->right = insertNode(node->right, e);

        else
            return node;

        node->height = 1 + max(height(node->left),
                               height(node->right));

        int balance = balanceFactor(node);

        // Left Left Case
        if (balance > 1 && e.id < node->left->data.id)
            return rightRotate(node);

        // Right Right Case
        if (balance < -1 && e.id > node->right->data.id)
            return leftRotate(node);

        // Left Right Case
        if (balance > 1 && e.id > node->left->data.id) {

            node->left = leftRotate(node->left);

            return rightRotate(node);
        }

        // Right Left Case
        if (balance < -1 && e.id < node->right->data.id) {

            node->right = rightRotate(node->right);

            return leftRotate(node);
        }

        return node;
    }

    // Delete tree from memory
    void clear(Node* node) {

        if (node == NULL)
            return;

        clear(node->left);
        clear(node->right);

        delete node;
    }

public:

    AVLTree() {
        root = NULL;
        count = 0;
    }

    void insert(Equipment e) {
        root = insertNode(root, e);
    }

    // Search equipment
    Equipment* search(int id) {

        Node* temp = root;

        while (temp != NULL) {

            if (id == temp->data.id)
                return &temp->data;

            else if (id < temp->data.id)
                temp = temp->left;

            else
                temp = temp->right;
        }

        return NULL;
    }

    int size() {
        return count;
    }

    size_t memoryUsage() {
        return sizeof(*this) + count * sizeof(Node);
    }

    ~AVLTree() {
        clear(root);
    }
};

void generateDataset(int n) {

    Equipment* records = new Equipment[n];

    for (int i = 0; i < n; i++) {
        records[i].id = i + 1;
        records[i].branch = (i / 200) + 1;
        records[i].type = (i % 5) + 1;
        records[i].member = 0;
    }

    // Shuffle equipment records
    mt19937 rng(2026);
    shuffle(records, records + n, rng);

    string filename = "equipment_" + to_string(n) + ".csv";

    ofstream file(filename);

    if (!file) {
        cout << "Error creating file!" << endl;
        delete[] records;
        return;
    }

    file << "ID,Branch,Type,Member\n";

    for (int i = 0; i < n; i++) {
        file << records[i].id << ","
             << records[i].branch << ","
             << records[i].type << ","
             << records[i].member << "\n";
    }

    file.close();
    delete[] records;

    cout << filename << " generated successfully!" << endl;
}
int loadDataset(string filename, Equipment* records, int capacity) {

    ifstream file(filename);

    if (!file) {
        cout << "File not found!" << endl;
        return 0;
    }

    string header;
    getline(file, header);

    int count = 0;
    char comma;

    while (count < capacity &&
           file >> records[count].id >> comma
                >> records[count].branch >> comma
                >> records[count].type >> comma
                >> records[count].member) {

        count++;
    }

    file.close();

    return count;
}
int runBenchmark(int n, int choice, int trial) {

    Equipment* records = new Equipment[n];

    string filename = "equipment_" + to_string(n) + ".csv";

    int total = loadDataset(filename, records, n);

    if (total != n) {
        delete[] records;
        return 1;
    }

    const int operations = 12000;

    int ids[operations];
    int tasks[operations];

    mt19937 rng(2026);

    // Generate identical operations for all structures
    for (int i = 0; i < operations; i++) {

        ids[i] = (rng() % n) + 1;

        // Approximately 10% missing IDs
        if (rng() % 10 == 0)
            ids[i] = n + 1;

        int random = rng() % 100;

        if (random < 40)
            tasks[i] = 1;

        else if (random < 70)
            tasks[i] = 2;

        else
            tasks[i] = 3;
    }

    // Start measuring build time
    auto start = chrono::steady_clock::now();

    LinkedList list;
    SortedArray sorted(choice == 2 ? n : 0);
    AVLTree tree;

    for (int i = 0; i < n; i++) {

        if (choice == 1)
            list.insert(records[i]);

        else if (choice == 2)
            sorted.insert(records[i]);

        else
            tree.insert(records[i]);
    }

    if (choice == 2)
        sorted.sortRecords();

    auto end = chrono::steady_clock::now();

    double buildTime =
        chrono::duration<double, milli>(end - start).count();

    size_t memory;
    string name;

    if (choice == 1) {
        name = "Linked List";
        memory = list.memoryUsage();
    }
    else if (choice == 2) {
        name = "Sorted Array";
        memory = sorted.memoryUsage();
    }
    else {
        name = "AVL Tree";
        memory = tree.memoryUsage();
    }

    unsigned long long checksum = 0;

    // Start measuring mixed operations
    start = chrono::steady_clock::now();

    for (int i = 0; i < operations; i++) {

        Equipment* e = NULL;

        if (choice == 1)
            e = list.search(ids[i]);

        else if (choice == 2)
            e = sorted.search(ids[i]);

        else
            e = tree.search(ids[i]);

        int result = 0;

        if (e == NULL) {
            result = 1;
        }

        // Search
        else if (tasks[i] == 1) {

            if (e->member == 0)
                result = 2;
            else
                result = 3;
        }

        // Allocate
        else if (tasks[i] == 2) {

            if (e->member == 0) {
                e->member = i + 1;
                result = 4;
            }
            else
                result = 5;
        }

        // Release
        else if (tasks[i] == 3) {

            if (e->member != 0) {
                e->member = 0;
                result = 6;
            }
            else
                result = 7;
        }

        checksum = checksum * 131 + result;
    }

    end = chrono::steady_clock::now();

    double executionTime =
        chrono::duration<double, milli>(end - start).count();

    // Measure peak RAM
    PROCESS_MEMORY_COUNTERS pmc;

    double peakRAM = -1;

    if (GetProcessMemoryInfo(GetCurrentProcess(),
                             &pmc, sizeof(pmc))) {

        peakRAM = pmc.PeakWorkingSetSize
                  / (1024.0 * 1024.0);
    }

    // Output benchmark results
    cout << fixed << setprecision(6);

    cout << n << ","
         << name << ","
         << trial << ","
         << operations << ","
         << buildTime << ","
         << executionTime << ","
         << memory << ","
         << peakRAM << ","
         << checksum << endl;

    delete[] records;

    return 0;
}

int main(int argc, char* argv[]) {
	    if (argc == 2 && string(argv[1]) == "--generate") {

        generateDataset(10000);
        generateDataset(25000);
        generateDataset(50000);
        generateDataset(100000);

        return 0;
    }

    if (argc == 5 && string(argv[1]) == "--bench") {

        return runBenchmark(
            atoi(argv[2]),
            atoi(argv[3]),
            atoi(argv[4])
        );
    }

    Equipment* records = new Equipment[100000];

    int n = loadDataset("equipment_100000.csv",
                        records, 100000);

    if (n == 0) {
        delete[] records;
        return 0;
    }

    cout << "SMART GYM EQUIPMENT ALLOCATION SYSTEM\n";
    cout << "Total Records: " << n << endl;

    cout << "\nSelect Data Structure:\n";
    cout << "1. Linked List\n";
    cout << "2. Sorted Array\n";
    cout << "3. AVL Tree\n";

    int choice;

    cout << "Enter choice: ";
    cin >> choice;

    if (choice < 1 || choice > 3 || !cin) {
        cout << "Invalid choice!\n";
        delete[] records;
        return 0;
    }

    LinkedList list;
    SortedArray sorted(choice == 2 ? n : 0);
    AVLTree tree;

    // Load selected data structure
    for (int i = 0; i < n; i++) {

        if (choice == 1)
            list.insert(records[i]);

        else if (choice == 2)
            sorted.insert(records[i]);

        else if (choice == 3)
            tree.insert(records[i]);
    }

    if (choice == 2)
        sorted.sortRecords();

    delete[] records;

    int option;

    while (true) {

        cout << "\n----- EQUIPMENT MENU -----\n";
        cout << "1. Search Equipment\n";
        cout << "2. Allocate Equipment\n";
        cout << "3. Release Equipment\n";
        cout << "0. Exit\n";

        cout << "Enter option: ";
        if (!(cin >> option))
            break;

        if (option == 0)
            break;

        if (option < 1 || option > 3) {
            cout << "Invalid option!\n";
            continue;
        }

        int id;

        cout << "Enter Equipment ID: ";
        if (!(cin >> id))
            break;

        Equipment* e = NULL;

        if (choice == 1)
            e = list.search(id);

        else if (choice == 2)
            e = sorted.search(id);

        else if (choice == 3)
            e = tree.search(id);

        if (e == NULL) {
            cout << "Equipment Not Found!\n";
            continue;
        }

        // Search Equipment
        if (option == 1) {

            cout << "ID: " << e->id << endl;
            cout << "Branch: " << e->branch << endl;
            cout << "Type: " << e->type << endl;

            if (e->member == 0)
                cout << "Status: Available\n";

            else {
                cout << "Status: Allocated\n";
                cout << "Member ID: "
                     << e->member << endl;
            }
        }

        // Allocate Equipment
        else if (option == 2) {

            if (e->member != 0) {
                cout << "Equipment already allocated!\n";
            }
            else {
                int member;

                cout << "Enter Member ID: ";
                if (!(cin >> member))
                    break;

                if (member <= 0) {
                    cout << "Invalid Member ID!\n";
                }
                else {
                    e->member = member;
                    cout << "Equipment Allocated Successfully!\n";
                }
            }
        }

        // Release Equipment
        else if (option == 3) {

            if (e->member == 0) {
                cout << "Equipment is already available!\n";
            }
            else {
                e->member = 0;
                cout << "Equipment Released Successfully!\n";
            }
        }
    }

    cout << "Program Ended.\n";

    return 0;
}
