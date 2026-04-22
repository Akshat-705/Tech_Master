#include <iostream>
#include <string>
#include <stack>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <chrono>
#include <fstream>
#include <iomanip>

using namespace std;

// ==========================================
// UTILITY: File Logger
// ==========================================
void logActivity(const string& studentName, const string& activity) {
    ofstream logFile("training_log.txt", ios::app);
    if (logFile.is_open()) {
        logFile << "[Student: " << studentName << "] " << activity << endl;
        logFile.close();
    }
}

// ==========================================
// MODULE 1: Data Structures (Expression Parser)
// ==========================================
int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/' || op == '%') return 2;
    if (op == '^') return 3;
    return 0;
}

void runExpressionConverter(string studentName) {
    cout << "\n---[ Module 1: Stack Visualizer (Infix to Postfix) ] ---\n";
    string infix, postfix = "";
    stack<char> s;
    
    cout << "Enter an Infix Expression (e.g., A+B*(C^D-E)): ";
    cin >> infix;
    logActivity(studentName, "Ran Expression Converter with: " + infix);

    cout << "\n[Step-by-Step Parsing]\n";
    for (char& ch : infix) {
        if (isalnum(ch)) {
            postfix += ch;
            cout << "Scanned '" << ch << "' -> Added to Postfix: " << postfix << "\n";
        } else if (ch == '(') {
            s.push(ch);
            cout << "Scanned '(' -> Pushed to Stack\n";
        } else if (ch == ')') {
            while (!s.empty() && s.top() != '(') {
                postfix += s.top();
                s.pop();
            }
            if (!s.empty()) s.pop(); // Remove '('
            cout << "Scanned ')' -> Popped operators until '(': " << postfix << "\n";
        } else {
            while (!s.empty() && precedence(s.top()) >= precedence(ch)) {
                postfix += s.top();
                s.pop();
            }
            s.push(ch);
            cout << "Scanned '" << ch << "' -> Pushed to Stack (Current Postfix: " << postfix << ")\n";
        }
    }
    
    while (!s.empty()) {
        postfix += s.top();
        s.pop();
    }
    cout << "\nFinal Postfix Expression: " << postfix << "\n";
}

// ==========================================
// MODULE 2: Algorithms (Time Complexity Analyzer)
// ==========================================
void runTimeComplexityAnalyzer(string studentName) {
    cout << "\n--- [ Module 2: Algorithm Time Complexity Analyzer ] ---\n";
    logActivity(studentName, "Ran Time Complexity Analyzer");
    
    // Generating a large array to actually show time difference
    vector<int> arr(20000);
    for(int i=0; i<20000; i++) arr[i] = i % 5000; // Will create many duplicates

    cout << "Analyzing an array of 20,000 elements for duplicates...\n";

    // 1. Brute Force O(N^2)
    auto start1 = chrono::high_resolution_clock::now();
    int dupCount1 = 0;
    for (int i = 0; i < arr.size(); i++) {
        for (int j = i + 1; j < arr.size(); j++) {
            if (arr[i] == arr[j]) { dupCount1++; break; }
        }
    }
    auto end1 = chrono::high_resolution_clock::now();
    auto duration1 = chrono::duration_cast<chrono::milliseconds>(end1 - start1).count();

    // 2. Optimized O(N) using Hash Set
    auto start2 = chrono::high_resolution_clock::now();
    int dupCount2 = 0;
    unordered_set<int> seen, duplicates;
    for (int num : arr) {
        if (seen.count(num)) { duplicates.insert(num); } 
        else { seen.insert(num); }
    }
    dupCount2 = duplicates.size();
    auto end2 = chrono::high_resolution_clock::now();
    auto duration2 = chrono::duration_cast<chrono::milliseconds>(end2 - start2).count();

    cout << "\n[Results]\n";
    cout << "1. Brute Force O(N^2) Time: " << duration1 << " ms\n";
    cout << "2. Hash Set O(N) Time     : " << duration2 << " ms\n";
    cout << "Conclusion: Hash Maps significantly optimize lookup operations!\n";
}

// ==========================================
// MODULE 3 & 4: OOP Concepts (Animals & Bank)
// ==========================================
class Animal {
public:
    virtual void sound() { cout << "Animal makes a sound\n"; }
    virtual void eat() { cout << "Animal eats food\n"; }
    virtual ~Animal() {}
};
class Dog : public Animal {
public:
    void sound() override { cout << "Dog barks: Woof Woof!\n"; }
    void eat() override { cout << "Dog eats bones\n"; }
};
class Cat : public Animal {
public:
    void sound() override { cout << "Cat meows: Meow Meow!\n"; }
    void eat() override { cout << "Cat drinks milk\n"; }
};

class Account {
protected:
    string accountHolder;
    double balance;
public:
    Account(string name, double bal) : accountHolder(name), balance(bal) {}
    virtual void deposit(double amount) {
        balance += amount;
        cout << "Deposited: $" << amount << "\n";
    }
    virtual void withdraw(double amount) {
        if (amount <= balance) { balance -= amount; cout << "Withdrawn: $" << amount << "\n"; } 
        else { cout << "Insufficient Balance!\n"; }
    }
    virtual void display() {
        cout << "Holder: " << accountHolder << " | Balance: $" << balance << "\n";
    }
    virtual ~Account() {}
};

class SavingsAccount : public Account {
    double interestRate;
public:
    SavingsAccount(string n, double b, double r) : Account(n, b), interestRate(r) {}
    void addInterest() {
        double interest = balance * interestRate / 100;
        balance += interest;
        cout << "Interest Added: $" << interest << "\n";
    }
    void display() override { cout << "[Savings] "; Account::display(); }
};

void runOOPModule(string studentName) {
    cout << "\n--- [ Module 3: Object-Oriented Programming ] ---\n";
    logActivity(studentName, "Ran OOP Module");
    
    cout << "\n1. Polymorphism Demonstration:\n";
    Animal* a1 = new Dog();
    Animal* a2 = new Cat();
    a1->sound(); a2->sound();
    delete a1; delete a2;

    cout << "\n2. Banking System (Inheritance & Encapsulation):\n";
    SavingsAccount myAcc(studentName, 1000.0, 5.0);
    myAcc.display();
    myAcc.deposit(500);
    myAcc.addInterest();
    myAcc.withdraw(2000); // Will trigger insufficient balance
    myAcc.withdraw(300);
    myAcc.display();
}

// ==========================================
// MODULE 5: System Design (LRU Cache Simulator)
// ==========================================
class LRUCache {
private:
    struct Node {
        int key, value;
        Node* prev; Node* next;
        Node(int k, int v) : key(k), value(v), prev(nullptr), next(nullptr) {}
    };
    int capacity;
    unordered_map<int, Node*> cache;
    Node *head, *tail;

    void addNode(Node* node) {
        node->next = head->next; node->prev = head;
        head->next->prev = node; head->next = node;
    }
    void deleteNode(Node* node) {
        Node* prevNode = node->prev; Node* nextNode = node->next;
        prevNode->next = nextNode; nextNode->prev = prevNode;
    }
public:
    LRUCache(int cap) : capacity(cap) {
        head = new Node(0, 0); tail = new Node(0, 0);
        head->next = tail; tail->prev = head;
    }
    ~LRUCache() { /* Cleanup omitted for brevity in simulator */ }

    int get(int key) {
        if (cache.find(key) != cache.end()) {
            Node* node = cache[key];
            deleteNode(node); addNode(node);
            return node->value;
        }
        return -1;
    }
    void put(int key, int value) {
        if (cache.find(key) != cache.end()) {
            Node* existingNode = cache[key];
            deleteNode(existingNode); cache.erase(key);
        }
        if (cache.size() == capacity) {
            Node* lru = tail->prev;
            cout << "Cache Full! Evicting LRU Key: " << lru->key << "\n";
            deleteNode(lru); cache.erase(lru->key);
        }
        Node* newNode = new Node(key, value);
        cache[key] = newNode; addNode(newNode);
    }
    void displayCache() {
        cout << "Current Cache State (Most to Least Recently Used):[ ";
        Node* curr = head->next;
        while(curr != tail) {
            cout << "{" << curr->key << ":" << curr->value << "} ";
            curr = curr->next;
        }
        cout << "]\n";
    }
};

void runLRUSimulator(string studentName) {
    cout << "\n--- [ Module 5: System Design - LRU Cache Simulator ] ---\n";
    logActivity(studentName, "Ran LRU Cache Simulator");
    cout << "Initializing Cache with Capacity = 3\n";
    LRUCache lru(3);
    
    int choice, key, val;
    while (true) {
        cout << "\n1. PUT  2. GET  3. SHOW CACHE  4. EXIT MODULE\nSelect: ";
        cin >> choice;
        if (choice == 1) {
            cout << "Enter Key and Value (e.g., 1 100): "; cin >> key >> val;
            lru.put(key, val);
        } else if (choice == 2) {
            cout << "Enter Key to Get: "; cin >> key;
            int res = lru.get(key);
            if (res == -1) cout << "Key not found (Cache Miss)!\n";
            else cout << "Found Value: " << res << " (Cache Hit! Moved to front)\n";
        } else if (choice == 3) {
            lru.displayCache();
        } else {
            break;
        }
    }
}

// ==========================================
// MAIN CONTROLLER
// ==========================================
int main() {
    string studentName;
    cout << "=================================================\n";
    cout << "  TechMaster: C++ Technical Training Simulator   \n";
    cout << "=================================================\n";
    cout << "Enter Student Name to Begin: ";
    getline(cin, studentName);
    
    logActivity(studentName, "Logged into the system");

    int choice;
    do {
        cout << "\n================ MAIN MENU ================\n";
        cout << "1. Stack & Expression Visualizer\n";
        cout << "2. Algorithm Time Complexity Analyzer\n";
        cout << "3. OOP & Banking Simulator\n";
        cout << "4. System Design: LRU Cache Simulator\n";
        cout << "5. Exit Platform\n";
        cout << "===========================================\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: runExpressionConverter(studentName); break;
            case 2: runTimeComplexityAnalyzer(studentName); break;
            case 3: runOOPModule(studentName); break;
            case 4: runLRUSimulator(studentName); break;
            case 5: cout << "Exiting... Check 'training_log.txt' for your session logs. Goodbye!\n"; break;
            default: cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 5);

    return 0;
}