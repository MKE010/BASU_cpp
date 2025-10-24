#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
#include <limits>

using namespace std;

struct Student {
    int studentID;
    string name;
    int units;
    double gpa;
    int securityCode;
    Student* next;
};

struct CodeNode {
    int code;
    CodeNode* next;
    CodeNode(int c): code(c), next(nullptr) {}
};

struct DelCodeNode {
    int code;
    DelCodeNode* next;
    DelCodeNode(int c): code(c), next(nullptr) {}
};

bool isCodeUsed(CodeNode* head, int code) {
    CodeNode* cur = head;
    while (cur) { if (cur->code == code) return true; cur = cur->next; }
    return false;
}
void pushCode(CodeNode*& head, int code) {
    CodeNode* n = new CodeNode(code);
    n->next = head;
    head = n;
}
void pushDelCode(DelCodeNode*& head, int code) {
    DelCodeNode* n = new DelCodeNode(code);
    n->next = head;
    head = n;
}
void freeCodes(CodeNode*& head) {
    CodeNode* cur = head;
    while (cur) { CodeNode* nx = cur->next; delete cur; cur = nx; }
    head = nullptr;
}
void freeDelCodes(DelCodeNode*& head) {
    DelCodeNode* cur = head;
    while (cur) { DelCodeNode* nx = cur->next; delete cur; cur = nx; }
    head = nullptr;
}

int generateUniqueCode(CodeNode* used) {
    const int MINC = 1000, MAXC = 9999;
    for (int attempt = 0; attempt < 10000; ++attempt) {
        int c = rand() % 9000 + 1000;
        if (!isCodeUsed(used, c)) return c;
    }
    for (int c = MINC; c <= MAXC; ++c) if (!isCodeUsed(used, c)) return c;
    return 1000;
}

Student* createNode(int id, const string& name, int units, double gpa, int code) {
    Student* p = new Student;
    p->studentID = id;
    p->name = name;
    p->units = units;
    p->gpa = gpa;
    p->securityCode = code;
    p->next = nullptr;
    return p;
}

Student* searchRecord(Student* head, int id) {
    Student* cur = head;
    while (cur) { if (cur->studentID == id) return cur; cur = cur->next; }
    return nullptr;
}

bool addToEnd(Student*& head, int id, const string& name, int units, double gpa, CodeNode*& usedCodes) {
    if (searchRecord(head, id)) return false;
    if (gpa < 0.0 || gpa > 20.0) return false;
    int code = generateUniqueCode(usedCodes);
    pushCode(usedCodes, code);
    Student* node = createNode(id, name, units, gpa, code);
    if (!head) { head = node; cout << "Created head. Security code: " << code << "\n"; return true; }
    Student* cur = head;
    while (cur->next) cur = cur->next;
    cur->next = node;
    cout << "Appended. Security code: " << code << "\n";
    return true;
}

bool deleteRecord(Student*& head, int id, DelCodeNode*& deletedCodes) {
    if (!head) return false;
    Student* cur = head;
    Student* prev = nullptr;
    while (cur && cur->studentID != id) { prev = cur; cur = cur->next; }
    if (!cur) return false;
    int code = cur->securityCode;
    if (!prev) { head = cur->next; delete cur; }
    else { prev->next = cur->next; delete cur; }
    pushDelCode(deletedCodes, code);
    return true;
}

bool updateGrades(Student* head, int id, int newUnits, double newGpa) {
    Student* node = searchRecord(head, id);
    if (!node) return false;
    if (newGpa < 0.0 || newGpa > 20.0) return false;
    node->units = newUnits;
    node->gpa = newGpa;
    return true;
}

void printStudent(const Student* s) {
    if (!s) return;
    cout << "-------------------------------------------\n";
    cout << "StudentID : " << s->studentID << "\n";
    cout << "Name      : " << s->name << "\n";
    cout << "Units     : " << s->units << "\n";
    cout << fixed << setprecision(2);
    cout << "GPA       : " << s->gpa << "\n";
    cout << "SecCode   : " << s->securityCode << " (fixed)\n";
}

void displayAllReverseHelper(const Student* node) {
    if (!node) return;
    displayAllReverseHelper(node->next);
    printStudent(node);
}
void displayAllReverse(const Student* head) {
    if (!head) { cout << "List is empty.\n"; return; }
    displayAllReverseHelper(head);
}

int totalUnits(const Student* head) {
    int sum = 0;
    while (head) { sum += head->units; head = head->next; }
    return sum;
}
double classAverageGPA(const Student* head) {
    int count = 0; double sum = 0.0;
    while (head) { sum += head->gpa; ++count; head = head->next; }
    return (count ? sum / count : 0.0);
}

void freeStudents(Student*& head) {
    Student* cur = head;
    while (cur) { Student* nx = cur->next; delete cur; cur = nx; }
    head = nullptr;
}

void flushCin() { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); }

int readInt(const string& prompt) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x) { flushCin(); return x; }
        cout << "Invalid integer input. Try again.\n";
        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}
double readDouble(const string& prompt) {
    double x;
    while (true) {
        cout << prompt;
        if (cin >> x) { flushCin(); return x; }
        cout << "Invalid numeric input. Try again.\n";
        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}
string readLine(const string& prompt) {
    cout << prompt;
    string s;
    getline(cin >> ws, s);
    return s;
}

string mkname(int id) { return string("S") + to_string(id); }

int runAutomatedTests(int iterations) {
    cout << "Running " << iterations << " randomized test iterations...\n";
    Student* head = nullptr;
    CodeNode* usedCodes = nullptr;
    DelCodeNode* deletedCodes = nullptr;
    int nextId = 1000;

    int activeCap = 20000;
    int *activeIds = new int[activeCap];
    int activeCount = 0;

    auto addRandom = [&](bool verbose=false)->bool{
        int id = nextId++;
        string name = mkname(id);
        int units = rand() % 100;
        double gpa = (rand() % 201) / 10.0;
        bool ok = addToEnd(head, id, name, units, gpa, usedCodes);
        if (!ok) return false;
        if (activeCount < activeCap) activeIds[activeCount++] = id;
        if (verbose) {
            Student* s = searchRecord(head, id);
            if (s) cout << "[ADD] id="<<id<<" code="<<s->securityCode<<" units="<<units<<" gpa="<<gpa<<"\n";
        }
        return true;
    };

    auto delRandom = [&](bool verbose=false)->bool{
        if (activeCount==0) return false;
        int idx = rand()%activeCount;
        int id = activeIds[idx];
        bool ok = deleteRecord(head, id, deletedCodes);
        if (!ok) return false;
        if (verbose) cout << "[DEL] id="<<id<<"\n";
        activeIds[idx] = activeIds[--activeCount];
        return true;
    };

    auto updRandom = [&](bool verbose=false)->bool{
        if (activeCount==0) return false;
        int idx = rand()%activeCount;
        int id = activeIds[idx];
        int units = rand()%120 - 20;
        double gpa = (rand()%201)/10.0;
        bool ok = updateGrades(head, id, units, gpa);
        if (!ok) return false;
        if (verbose) cout << "[UPD] id="<<id<<" newUnits="<<units<<" newGpa="<<gpa<<"\n";
        return true;
    };

    for (int i=0;i<10;i++) addRandom();

    bool all_ok = true;
    const int MAXC = 10000;
    int *snapshotCodes = new int[MAXC];
    int snapshotCount = 0;
    int *snapshotIds = new int[MAXC];

    for (int iter=0; iter<iterations; ++iter) {
        int op = rand()%3;
        if (op==0) addRandom();
        else if (op==1) delRandom();
        else updRandom();

        snapshotCount = 0;
        Student* cur = head;
        while (cur && snapshotCount < MAXC) {
            snapshotIds[snapshotCount] = cur->studentID;
            snapshotCodes[snapshotCount] = cur->securityCode;
            snapshotCount++;
            cur = cur->next;
        }

        for (int i=0;i<snapshotCount;i++) {
            Student* s = searchRecord(head, snapshotIds[i]);
            if (!s) continue;
            if (s->securityCode != snapshotCodes[i]) {
                cout << "ERROR: security code changed for id="<<snapshotIds[i]<<" before="<<snapshotCodes[i]<<" after="<<s->securityCode<<"\n";
                all_ok = false;
            }
        }
    }

    bool uniqueness_ok = true;
    for (Student* a=head; a; a=a->next) {
        for (Student* b=a->next; b; b=b->next) {
            if (a->securityCode == b->securityCode) {
                cout << "ERROR: duplicate active security codes: " << a->securityCode << "\n";
                uniqueness_ok = false;
            }
        }
    }
    for (Student* a=head; a; a=a->next) {
        for (DelCodeNode* d=deletedCodes; d; d=d->next) {
            if (a->securityCode == d->code) {
                cout << "ERROR: active code equals deleted code: "<<a->securityCode<<"\n";
                uniqueness_ok = false;
            }
        }
    }

    if (all_ok && uniqueness_ok) cout << "All randomized tests passed: security codes remained fixed and deleted codes preserved.\n";
    else cout << "Some tests failed; see errors above.\n";

    delete[] activeIds;
    delete[] snapshotCodes;
    delete[] snapshotIds;
    freeStudents(head);
    freeCodes(usedCodes);
    freeDelCodes(deletedCodes);
    return (all_ok && uniqueness_ok) ? 0 : 1;
}

void showMenu() {
    cout << "\n--- Student Records Menu ---\n";
    cout << "1) Add new record\n";
    cout << "2) Delete record by studentID\n";
    cout << "3) Search record by studentID\n";
    cout << "4) Update grades (units & GPA)\n";
    cout << "5) Display all records (most recent -> oldest)\n";
    cout << "6) Class stats (total units, avg GPA)\n";
    cout << "7) Run automated randomized tests (100 iterations)\n";
    cout << "8) Exit\n";
}

int main() {
    srand((unsigned)time(nullptr));
    Student* head = nullptr;
    CodeNode* usedCodes = nullptr;
    DelCodeNode* deletedCodes = nullptr;

    while (true) {
        showMenu();
        int choice = readInt("Choose: ");
        if (choice == 1) {
            int id = readInt("Enter studentID (int): ");
            string name = readLine("Enter name: ");
            int units = readInt("Enter units (int, no limit): ");
            double gpa = readDouble("Enter GPA (0..20): ");
            if (gpa < 0.0 || gpa > 20.0) {
                cout << "GPA must be between 0 and 20. Record not added.\n";
                continue;
            }
            bool ok = addToEnd(head, id, name, units, gpa, usedCodes);
            cout << (ok ? "Record added.\n" : "studentID already exists — not added.\n");
        } else if (choice == 2) {
            int id = readInt("Enter studentID to delete: ");
            bool ok = deleteRecord(head, id, deletedCodes);
            cout << (ok ? "Deleted.\n" : "Not found.\n");
        } else if (choice == 3) {
            int id = readInt("Enter studentID to search: ");
            Student* p = searchRecord(head, id);
            if (p) printStudent(p);
            else cout << "Not found.\n";
        } else if (choice == 4) {
            int id = readInt("Enter studentID to update: ");
            int units = readInt("New units (int, no limit): ");
            double gpa = readDouble("New GPA (0..20): ");
            bool ok = updateGrades(head, id, units, gpa);
            cout << (ok ? "Updated (code unchanged).\n" : "Not found or invalid GPA.\n");
        } else if (choice == 5) {
            displayAllReverse(head);
        } else if (choice == 6) {
            cout << "Total units: " << totalUnits(head) << "\n";
            cout << "Class avg GPA: " << fixed << setprecision(3) << classAverageGPA(head) << "\n";
        } else if (choice == 7) {
            int res = runAutomatedTests(100);
            cout << "Automated tests finished with code: " << res << "\n";
        } else if (choice == 8) {
            cout << "Freeing memory and exiting...\n";
            freeStudents(head);
            freeCodes(usedCodes);
            freeDelCodes(deletedCodes);
            break;
        } else {
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}