// ============================================================================
// EmergencyTriage.cpp - Pure C++ Console Application (No GUI / No Qt)
// ============================================================================
// Combines Models, Queue, Stack, PatientBST, ObservationList, TriageManager,
// and a complete interactive console menu in standard C++.
// ============================================================================

#include <iostream>
#include <string>
#include <algorithm>
#include <limits>

// ============================================================================
// 1. Models (from Models.h)
// ============================================================================

enum class Priority { High, Medium, Low };
enum class PatientStatus { Waiting, InService, Completed };

struct Patient {
    int caseID;
    std::string name;
    int age;
    Priority priority;
    std::string arrivalTime;
    PatientStatus status;
};

struct Observation {
    int observationID;
    int caseID;
    std::string note;
    std::string date;
};

struct PriorityChange {
    int caseID;
    Priority oldPriority;
    Priority newPriority;
};

// ============================================================================
// 2. Queue (from Queue.h & Queue.cpp)
// ============================================================================

const int MAX_SIZE = 100;

class Queue {
private:
    int queueArr[MAX_SIZE];
    int frontIndex;
    int rearIndex;
    int count;

public:
    Queue();

    bool enqueue(int caseID);
    int  dequeue();
    int  front() const;
    bool contains(int caseID) const;
    bool remove(int caseID);
    int  getAll(int arr[], int capacity) const;
    int  size() const;
    bool isEmpty() const;
    bool isFull() const;
    void clear();
    void display() const;
};

Queue::Queue() {
    frontIndex = -1;
    rearIndex = -1;
    count = 0;
}

bool Queue::isEmpty() const {
    return (count == 0);
}

bool Queue::isFull() const {
    return (count == MAX_SIZE);
}

bool Queue::enqueue(int caseID) {
    if (isFull()) {
        std::cout << "Queue is Full (Overflow)\n";
        return false;
    }

    if (isEmpty()) {
        frontIndex = 0;
        rearIndex = 0;
    }
    else {
        rearIndex = (rearIndex + 1) % MAX_SIZE;
    }

    queueArr[rearIndex] = caseID;
    count++;
    return true;
}

int Queue::dequeue() {
    if (isEmpty()) {
        std::cout << "Queue is Empty (Underflow)\n";
        return -1;
    }

    int removed = queueArr[frontIndex];
    count--;

    if (count == 0) {
        frontIndex = -1;
        rearIndex = -1;
    }
    else {
        frontIndex = (frontIndex + 1) % MAX_SIZE;
    }

    return removed;
}

int Queue::front() const {
    if (isEmpty()) {
        std::cout << "Queue is Empty\n";
        return -1;
    }
    return queueArr[frontIndex];
}

bool Queue::contains(int caseID) const {
    for (int i = 0; i < count; i++) {
        int index = (frontIndex + i) % MAX_SIZE;
        if (queueArr[index] == caseID)
            return true;
    }
    return false;
}

bool Queue::remove(int caseID) {
    bool found = false;
    int n = count;
    for (int i = 0; i < n; i++) {
        int id = dequeue();
        if (id == caseID && !found)
            found = true;
        else
            enqueue(id);
    }
    return found;
}

int Queue::size() const {
    return count;
}

void Queue::clear() {
    frontIndex = -1;
    rearIndex = -1;
    count = 0;
}

void Queue::display() const {
    if (isEmpty()) {
        std::cout << "Queue is Empty\n";
        return;
    }

    std::cout << "Queue elements: ";
    for (int i = 0; i < count; i++) {
        int index = (frontIndex + i) % MAX_SIZE;
        std::cout << queueArr[index] << " ";
    }
    std::cout << std::endl;
}

int Queue::getAll(int arr[], int capacity) const {
    int n = 0;
    for (int i = 0; i < count && n < capacity; i++)
        arr[n++] = queueArr[(frontIndex + i) % MAX_SIZE];
    return n;
}

// ============================================================================
// 3. Stack (from Stack.h & Stack.cpp)
// ============================================================================

class Stack
{
    PriorityChange changes[100];
    int top;

public:
    Stack();
    ~Stack();

    bool isEmpty() const;
    int size() const;
    bool push(const PriorityChange& p);
    bool pop(PriorityChange& p);
    bool peek(PriorityChange& p) const;
    void clear();

    int getAll(PriorityChange arr[], int capacity) const;
    int search(int id) const;

    // Bubble sort by new priority (High first). Returns the sorted copy.
    int sortByPriority(PriorityChange arr[], int capacity) const;
};

Stack::Stack() { top = -1; }
Stack::~Stack() { clear(); }

bool Stack::isEmpty() const { return top == -1; }
int Stack::size() const { return top + 1; }

bool Stack::push(const PriorityChange& p)
{
    if (top == 99) return false;
    changes[++top] = p;
    return true;
}

bool Stack::pop(PriorityChange& p)
{
    if (isEmpty()) return false;
    p = changes[top--];
    return true;
}

bool Stack::peek(PriorityChange& p) const
{
    if (isEmpty()) return false;
    p = changes[top];
    return true;
}

void Stack::clear() { top = -1; }

int Stack::getAll(PriorityChange arr[], int capacity) const
{
    int count = 0;
    for (int i = top; i >= 0 && count < capacity; i--)
        arr[count++] = changes[i];
    return count;
}

// Linear search from the top: returns the position (1 = top) of the latest
// change for this case, or -1 if the case has no change.
int Stack::search(int id) const
{
    for (int i = top; i >= 0; i--)
        if (changes[i].caseID == id) return top - i + 1;
    return -1;
}

int Stack::sortByPriority(PriorityChange arr[], int capacity) const
{
    int n = getAll(arr, capacity);
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if ((int)arr[j].newPriority > (int)arr[j + 1].newPriority)
                std::swap(arr[j], arr[j + 1]);
    return n;
}

// ============================================================================
// 4. PatientBST
// ============================================================================

class PatientBST {
private:
    struct Node {
        Patient data;
        Node* left;
        Node* right;
        Node(const Patient& p) : data(p), left(nullptr), right(nullptr) {}
    };

    Node* root;

    void destroy(Node* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

    Node* insertRec(Node* node, const Patient& p) {
        if (!node) return new Node(p);
        if (p.caseID < node->data.caseID)
            node->left = insertRec(node->left, p);
        else if (p.caseID > node->data.caseID)
            node->right = insertRec(node->right, p);
        else
            node->data = p;
        return node;
    }

    Node* findNode(Node* node, int id) const {
        if (!node) return nullptr;
        if (id == node->data.caseID) return node;
        if (id < node->data.caseID) return findNode(node->left, id);
        return findNode(node->right, id);
    }

    Node* findMin(Node* node) const {
        while (node && node->left) node = node->left;
        return node;
    }

    Node* removeRec(Node* node, int id) {
        if (!node) return nullptr;
        if (id < node->data.caseID) {
            node->left = removeRec(node->left, id);
        } else if (id > node->data.caseID) {
            node->right = removeRec(node->right, id);
        } else {
            if (!node->left) {
                Node* r = node->right;
                delete node;
                return r;
            }
            if (!node->right) {
                Node* l = node->left;
                delete node;
                return l;
            }
            Node* succ = findMin(node->right);
            node->data = succ->data;
            node->right = removeRec(node->right, succ->data.caseID);
        }
        return node;
    }

    void inorderRec(Node* node, Patient arr[], int capacity, int& count) const {
        if (!node || count >= capacity) return;
        inorderRec(node->left, arr, capacity, count);
        if (count < capacity) arr[count++] = node->data;
        inorderRec(node->right, arr, capacity, count);
    }

public:
    PatientBST() : root(nullptr) {}
    ~PatientBST() { destroy(root); }

    bool searchPatient(int id) const {
        return findNode(root, id) != nullptr;
    }

    void insertPatient(const Patient& p) {
        root = insertRec(root, p);
    }

    bool getPatient(int id, Patient& out) const {
        Node* n = findNode(root, id);
        if (!n) return false;
        out = n->data;
        return true;
    }

    void updatePatient(const Patient& p) {
        Node* n = findNode(root, p.caseID);
        if (n) n->data = p;
    }

    void removePatient(int id) {
        root = removeRec(root, id);
    }

    int getAllInorder(Patient arr[], int capacity) const {
        int count = 0;
        inorderRec(root, arr, capacity, count);
        return count;
    }
};

// ============================================================================
// 5. ObservationList
// ============================================================================

class ObservationList {
private:
    struct Node {
        Observation data;
        Node* next;
        Node(const Observation& o) : data(o), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    int count;

public:
    ObservationList() : head(nullptr), tail(nullptr), count(0) {}

    ~ObservationList() {
        Node* cur = head;
        while (cur) {
            Node* nxt = cur->next;
            delete cur;
            cur = nxt;
        }
    }

    int size() const { return count; }

    void insert(const Observation& o) {
        Node* node = new Node(o);
        if (!head) {
            head = tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
        count++;
    }

    bool remove(int observationID) {
        Node* cur = head;
        Node* prev = nullptr;
        while (cur) {
            if (cur->data.observationID == observationID) {
                if (prev) prev->next = cur->next;
                else head = cur->next;
                if (cur == tail) tail = prev;
                delete cur;
                count--;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

    void removeByCaseID(int caseID) {
        Node* cur = head;
        Node* prev = nullptr;
        while (cur) {
            if (cur->data.caseID == caseID) {
                Node* toDelete = cur;
                if (prev) prev->next = cur->next;
                else head = cur->next;
                if (cur == tail) tail = prev;
                cur = cur->next;
                delete toDelete;
                count--;
            } else {
                prev = cur;
                cur = cur->next;
            }
        }
    }

    int getAll(Observation arr[], int capacity) const {
        int n = 0;
        Node* cur = head;
        while (cur && n < capacity) {
            arr[n++] = cur->data;
            cur = cur->next;
        }
        return n;
    }
};

// ============================================================================
// 6. TriageManager (from TriageManager.cpp)
// ============================================================================

class TriageManager {
public:
    static const int MAX_PATIENTS = 400;
    static const int MAX_OBSERVATIONS = 500;
    static const int MAX_HISTORY = 100;

private:
    PatientBST patients;
    Queue high;
    Queue medium;
    Queue low;
    Stack history;
    ObservationList observations;
    int patientCount;
    int nextObservationID;

    Queue& queueFor(Priority p);

public:
    TriageManager();

    std::string registerPatient(const Patient& p);
    std::string updateDetails(int id, const std::string& name, int age, const std::string& arrival);
    std::string removePatient(int id);
    std::string changePriority(int id, Priority newPriority);
    std::string undoLastChange();
    std::string callNext(Patient& called);
    std::string completePatient(int id);
    std::string addObservation(int caseID, const std::string& note, const std::string& date);
    std::string removeObservation(int observationID);

    bool getPatient(int id, Patient& out);
    int allPatients(Patient arr[], int capacity);
    int waitingPatients(Patient arr[], int capacity);
    int historyList(PriorityChange arr[], int capacity, bool sortedByPriority);
    int historyPosition(int caseID);
    int observationList(Observation arr[], int capacity);
    int waitingCount(Priority p);
    int totalPatients() const;
    bool nextPatient(Patient& out);
};

TriageManager::TriageManager() : patientCount(0), nextObservationID(1) {}

Queue& TriageManager::queueFor(Priority p)
{
    if (p == Priority::High) return high;
    if (p == Priority::Medium) return medium;
    return low;
}

std::string TriageManager::registerPatient(const Patient& p)
{
    if (p.caseID <= 0) return "Case ID must be a positive number.";
    if (p.name.empty()) return "Name cannot be empty.";
    if (p.age < 1 || p.age > 120) return "Age must be between 1 and 120.";
    if (patientCount >= MAX_PATIENTS) return "System limit reached (400 patients).";
    if (patients.searchPatient(p.caseID)) return "This Case ID already exists.";

    Queue& q = queueFor(p.priority);
    if (q.isFull()) return "The waiting queue for this priority is full.";

    Patient np = p;
    np.status = PatientStatus::Waiting;
    patients.insertPatient(np);
    q.enqueue(np.caseID);
    patientCount++;
    return "";
}

std::string TriageManager::updateDetails(int id, const std::string& name, int age, const std::string& arrival)
{
    Patient p;
    if (!patients.getPatient(id, p)) return "Case not found.";
    if (name.empty()) return "Name cannot be empty.";
    if (age < 1 || age > 120) return "Age must be between 1 and 120.";
    p.name = name;
    p.age = age;
    if (!arrival.empty()) p.arrivalTime = arrival;
    patients.updatePatient(p);
    return "";
}

std::string TriageManager::removePatient(int id)
{
    if (!patients.searchPatient(id)) return "Case not found.";
    high.remove(id);
    medium.remove(id);
    low.remove(id);
    observations.removeByCaseID(id);
    patients.removePatient(id);
    patientCount--;
    return "";
}

std::string TriageManager::changePriority(int id, Priority newPriority)
{
    Patient p;
    if (!patients.getPatient(id, p)) return "Case not found.";
    if (p.status != PatientStatus::Waiting) return "Only waiting patients can change priority.";
    if (p.priority == newPriority) return "The new priority is the same as the current one.";
    if (history.size() >= MAX_HISTORY) return "Priority history is full (100 changes).";

    Queue& target = queueFor(newPriority);
    if (target.isFull()) return "The waiting queue for the new priority is full.";

    queueFor(p.priority).remove(id);
    target.enqueue(id);

    PriorityChange c = { id, p.priority, newPriority };
    history.push(c);

    p.priority = newPriority;
    patients.updatePatient(p);
    return "";
}

std::string TriageManager::undoLastChange()
{
    PriorityChange c;
    if (!history.peek(c)) return "Nothing to undo.";

    Patient p;
    if (!patients.getPatient(c.caseID, p) || p.status != PatientStatus::Waiting || p.priority != c.newPriority) {
        history.pop(c);
        return "This change can no longer be undone (the patient was removed or already called). It was dropped from the history.";
    }

    Queue& back = queueFor(c.oldPriority);
    if (back.isFull()) return "The queue of the old priority is full.";

    history.pop(c);
    queueFor(p.priority).remove(c.caseID);
    back.enqueue(c.caseID);
    p.priority = c.oldPriority;
    patients.updatePatient(p);
    return "";
}

std::string TriageManager::callNext(Patient& called)
{
    Queue* q = 0;
    if (!high.isEmpty()) q = &high;
    else if (!medium.isEmpty()) q = &medium;
    else if (!low.isEmpty()) q = &low;
    if (q == 0) return "No waiting patients.";

    int id = q->dequeue();
    Patient p;
    patients.getPatient(id, p);
    p.status = PatientStatus::InService;
    patients.updatePatient(p);
    called = p;
    return "";
}

std::string TriageManager::completePatient(int id)
{
    Patient p;
    if (!patients.getPatient(id, p)) return "Case not found.";
    if (p.status != PatientStatus::InService) return "Only a patient who is in service can be completed.";
    p.status = PatientStatus::Completed;
    patients.updatePatient(p);
    return "";
}

std::string TriageManager::addObservation(int caseID, const std::string& note, const std::string& date)
{
    if (!patients.searchPatient(caseID)) return "Case not found.";
    if (note.empty()) return "The observation note cannot be empty.";
    if (observations.size() >= MAX_OBSERVATIONS) return "Observation limit reached (500).";

    Observation o;
    o.observationID = nextObservationID++;
    o.caseID = caseID;
    o.note = note;
    o.date = date;
    observations.insert(o);
    return "";
}

std::string TriageManager::removeObservation(int observationID)
{
    if (!observations.remove(observationID)) return "Observation not found.";
    return "";
}

bool TriageManager::getPatient(int id, Patient& out) { return patients.getPatient(id, out); }

int TriageManager::allPatients(Patient arr[], int capacity) { return patients.getAllInorder(arr, capacity); }

int TriageManager::waitingPatients(Patient arr[], int capacity)
{
    Queue* queues[3] = { &high, &medium, &low };
    int ids[100];
    int count = 0;
    for (int k = 0; k < 3; k++) {
        int n = queues[k]->getAll(ids, 100);
        for (int i = 0; i < n && count < capacity; i++) {
            Patient p;
            if (patients.getPatient(ids[i], p)) arr[count++] = p;
        }
    }
    return count;
}

int TriageManager::historyList(PriorityChange arr[], int capacity, bool sortedByPriority)
{
    if (sortedByPriority) return history.sortByPriority(arr, capacity);
    return history.getAll(arr, capacity);
}

int TriageManager::historyPosition(int caseID) { return history.search(caseID); }

int TriageManager::observationList(Observation arr[], int capacity) { return observations.getAll(arr, capacity); }

int TriageManager::waitingCount(Priority p) { return queueFor(p).size(); }

int TriageManager::totalPatients() const { return patientCount; }

bool TriageManager::nextPatient(Patient& out)
{
    int id = -1;
    if (!high.isEmpty()) id = high.front();
    else if (!medium.isEmpty()) id = medium.front();
    else if (!low.isEmpty()) id = low.front();
    if (id < 0) return false;
    return patients.getPatient(id, out);
}

// ============================================================================
// 7. Console Interface (replaces Qt GUI)
// ============================================================================

static std::string priorityText(Priority p)
{
    if (p == Priority::High) return "High";
    if (p == Priority::Medium) return "Medium";
    return "Low";
}

static std::string statusText(PatientStatus s)
{
    if (s == PatientStatus::Waiting) return "Waiting";
    if (s == PatientStatus::InService) return "In service";
    return "Completed";
}

static int readInt(const std::string& prompt)
{
    int val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return val;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid number. Please try again.\n";
    }
}

static std::string readLine(const std::string& prompt)
{
    std::string s;
    std::cout << prompt;
    std::getline(std::cin, s);
    return s;
}

static Priority readPriority()
{
    while (true) {
        int c = readInt("Priority (0 = High, 1 = Medium, 2 = Low): ");
        if (c == 0) return Priority::High;
        if (c == 1) return Priority::Medium;
        if (c == 2) return Priority::Low;
        std::cout << "Please enter 0, 1, or 2.\n";
    }
}

static void printSummary(TriageManager& triage)
{
    int hi = triage.waitingCount(Priority::High);
    int me = triage.waitingCount(Priority::Medium);
    int lo = triage.waitingCount(Priority::Low);

    std::cout << "\n--- Dashboard Summary ---\n";
    std::cout << "Total Patients : " << triage.totalPatients() << "\n";
    std::cout << "Waiting        : " << (hi + me + lo)
              << " (High: " << hi << ", Medium: " << me << ", Low: " << lo << ")\n";

    Patient next;
    if (triage.nextPatient(next)) {
        std::cout << "Next Patient   : ID " << next.caseID << " - " << next.name
                  << " (" << priorityText(next.priority) << ")\n";
    } else {
        std::cout << "Next Patient   : None\n";
    }
}

int main()
{
    TriageManager triage;

    while (true) {
        std::cout << "\n====================================\n";
        std::cout << "      Emergency Triage System       \n";
        std::cout << "====================================\n";
        std::cout << " 1. Register Patient\n";
        std::cout << " 2. Update Patient Details\n";
        std::cout << " 3. Search Patient by ID\n";
        std::cout << " 4. Delete Patient\n";
        std::cout << " 5. Change Patient Priority\n";
        std::cout << " 6. Undo Last Priority Change\n";
        std::cout << " 7. Call Next Patient\n";
        std::cout << " 8. Complete Patient (In Service -> Completed)\n";
        std::cout << " 9. Add Observation\n";
        std::cout << "10. Delete Observation\n";
        std::cout << "11. Show All Patients\n";
        std::cout << "12. Show Waiting Queue & Summary\n";
        std::cout << "13. Show Observations\n";
        std::cout << "14. Show Priority Change History\n";
        std::cout << " 0. Exit\n";

        int choice = readInt("Choose an option: ");
        if (choice == 0) break;

        if (choice == 1) {
            Patient p;
            p.caseID = readInt("Case ID: ");
            p.name = readLine("Name: ");
            p.age = readInt("Age: ");
            p.priority = readPriority();
            p.arrivalTime = readLine("Arrival Time (e.g. 10:30 AM): ");
            p.status = PatientStatus::Waiting;

            std::string err = triage.registerPatient(p);
            std::cout << (err.empty() ? "Patient registered successfully.\n" : ("Error: " + err + "\n"));
        }
        else if (choice == 2) {
            int id = readInt("Case ID to update: ");
            std::string name = readLine("New Name: ");
            int age = readInt("New Age: ");
            std::string arrival = readLine("New Arrival Time (leave empty to keep current): ");

            std::string err = triage.updateDetails(id, name, age, arrival);
            std::cout << (err.empty() ? "Patient updated successfully.\n" : ("Error: " + err + "\n"));
        }
        else if (choice == 3) {
            int id = readInt("Case ID to search: ");
            Patient p;
            if (!triage.getPatient(id, p)) {
                std::cout << "Case not found.\n";
            } else {
                std::cout << "Case " << p.caseID << ": " << p.name << ", Age " << p.age
                          << "\nPriority: " << priorityText(p.priority)
                          << "\nArrival: " << p.arrivalTime
                          << "\nStatus: " << statusText(p.status) << "\n";
                int pos = triage.historyPosition(id);
                if (pos > 0)
                    std::cout << "Latest priority change is #" << pos << " from the top of history.\n";
            }
        }
        else if (choice == 4) {
            int id = readInt("Case ID to delete: ");
            std::string err = triage.removePatient(id);
            std::cout << (err.empty() ? "Patient deleted successfully.\n" : ("Error: " + err + "\n"));
        }
        else if (choice == 5) {
            int id = readInt("Case ID: ");
            Priority np = readPriority();
            std::string err = triage.changePriority(id, np);
            std::cout << (err.empty() ? "Priority updated successfully.\n" : ("Error: " + err + "\n"));
        }
        else if (choice == 6) {
            std::string err = triage.undoLastChange();
            std::cout << (err.empty() ? "Last priority change undone.\n" : ("Notice: " + err + "\n"));
        }
        else if (choice == 7) {
            Patient called;
            std::string err = triage.callNext(called);
            if (!err.empty()) {
                std::cout << "Notice: " << err << "\n";
            } else {
                std::cout << "Now serving: " << called.caseID << " - " << called.name
                          << " (" << priorityText(called.priority) << ")\n";
            }
        }
        else if (choice == 8) {
            int id = readInt("Case ID to complete: ");
            std::string err = triage.completePatient(id);
            std::cout << (err.empty() ? "Patient marked as Completed.\n" : ("Error: " + err + "\n"));
        }
        else if (choice == 9) {
            int id = readInt("Case ID: ");
            std::string note = readLine("Observation Note: ");
            std::string date = readLine("Date (YYYY-MM-DD): ");
            std::string err = triage.addObservation(id, note, date);
            std::cout << (err.empty() ? "Observation added.\n" : ("Error: " + err + "\n"));
        }
        else if (choice == 10) {
            int obsID = readInt("Observation ID to delete: ");
            std::string err = triage.removeObservation(obsID);
            std::cout << (err.empty() ? "Observation deleted.\n" : ("Error: " + err + "\n"));
        }
        else if (choice == 11) {
            Patient arr[TriageManager::MAX_PATIENTS];
            int n = triage.allPatients(arr, TriageManager::MAX_PATIENTS);
            if (n == 0) {
                std::cout << "No patients registered.\n";
            } else {
                std::cout << "\n--- All Patients (" << n << ") ---\n";
                for (int i = 0; i < n; i++) {
                    std::cout << "ID: " << arr[i].caseID
                              << " | Name: " << arr[i].name
                              << " | Age: " << arr[i].age
                              << " | Priority: " << priorityText(arr[i].priority)
                              << " | Arrival: " << arr[i].arrivalTime
                              << " | Status: " << statusText(arr[i].status) << "\n";
                }
            }
        }
        else if (choice == 12) {
            printSummary(triage);
            Patient arr[TriageManager::MAX_PATIENTS];
            int n = triage.waitingPatients(arr, TriageManager::MAX_PATIENTS);
            if (n == 0) {
                std::cout << "Waiting queue is empty.\n";
            } else {
                std::cout << "\n--- Waiting Queue (" << n << ") ---\n";
                for (int i = 0; i < n; i++) {
                    std::cout << "ID: " << arr[i].caseID
                              << " | Name: " << arr[i].name
                              << " | Age: " << arr[i].age
                              << " | Priority: " << priorityText(arr[i].priority)
                              << " | Arrival: " << arr[i].arrivalTime << "\n";
                }
            }
        }
        else if (choice == 13) {
            Observation arr[TriageManager::MAX_OBSERVATIONS];
            int n = triage.observationList(arr, TriageManager::MAX_OBSERVATIONS);
            if (n == 0) {
                std::cout << "No observations recorded.\n";
            } else {
                std::cout << "\n--- Observations (" << n << ") ---\n";
                for (int i = 0; i < n; i++) {
                    std::cout << "ObsID: " << arr[i].observationID
                              << " | CaseID: " << arr[i].caseID
                              << " | Date: " << arr[i].date
                              << " | Note: " << arr[i].note << "\n";
                }
            }
        }
        else if (choice == 14) {
            int sortOpt = readInt("Sort by priority? (1 = Yes, 0 = No): ");
            PriorityChange arr[TriageManager::MAX_HISTORY];
            int n = triage.historyList(arr, TriageManager::MAX_HISTORY, sortOpt == 1);
            if (n == 0) {
                std::cout << "No priority changes recorded.\n";
            } else {
                std::cout << "\n--- Priority Change History (" << n << ") ---\n";
                for (int i = 0; i < n; i++) {
                    std::cout << "CaseID: " << arr[i].caseID
                              << " | Old: " << priorityText(arr[i].oldPriority)
                              << " -> New: " << priorityText(arr[i].newPriority) << "\n";
                }
            }
        }
        else {
            std::cout << "Invalid option.\n";
        }
    }

    return 0;
}
