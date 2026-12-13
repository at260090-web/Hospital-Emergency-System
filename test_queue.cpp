#include <iostream>
#include <string>
#include "Queue.h"
using namespace std;

int passed = 0, failed = 0;

void check(const string& name, bool condition) {
    if (condition) {
        cout << "[PASS] " << name << endl;
        passed++;
    }
    else {
        cout << "[FAIL] " << name << endl;
        failed++;
    }
}

int main() {
    cout << boolalpha;

    Queue q;
    cout << "Enqueue 101: " << (q.enqueue(101) ? "Success" : "Failed") << endl;
    cout << "Enqueue 102: " << (q.enqueue(102) ? "Success" : "Failed") << endl;

    cout << "\nFront: " << q.front() << endl;
    cout << "Dequeue: " << q.dequeue() << endl;

    cout << "\nQueue Size: " << q.size() << endl;
    cout << "Contains 102: " << q.contains(102) << endl;
    cout << "Contains 101: " << q.contains(101) << endl;

    cout << "\n===== Tests =====\n";

    Queue highQueue, mediumQueue, lowQueue;

    check("Add first patient", highQueue.enqueue(1));
    check("Add second patient", highQueue.enqueue(2));
    check("front() returns first ID", highQueue.front() == 1);
    check("dequeue() returns first ID", highQueue.dequeue() == 1);
    check("front() after dequeue", highQueue.front() == 2);
    check("contains existing ID", highQueue.contains(2) == true);
    check("contains removed ID", highQueue.contains(1) == false);
    check("contains missing ID", highQueue.contains(999) == false);
    check("size() is correct", highQueue.size() == 1);

    highQueue.clear();
    check("clear() makes queue empty", highQueue.isEmpty() && highQueue.size() == 0);

    mediumQueue.enqueue(50);
    lowQueue.enqueue(70);
    lowQueue.enqueue(71);
    check("mediumQueue size is 1", mediumQueue.size() == 1);
    check("lowQueue size is 2", lowQueue.size() == 2);
    check("highQueue still empty", highQueue.isEmpty());

    check("FIFO: first out is 70", lowQueue.dequeue() == 70);
    check("FIFO: second out is 71", lowQueue.dequeue() == 71);
    check("queue empty after removing all", lowQueue.isEmpty());

    check("dequeue on empty returns -1", lowQueue.dequeue() == -1);
    check("front on empty returns -1", lowQueue.front() == -1);

    Queue fullQ;
    for (int i = 0; i < MAX_SIZE; i++)
        fullQ.enqueue(i);
    check("queue becomes full", fullQ.isFull());
    check("enqueue on full fails", fullQ.enqueue(500) == false);

    fullQ.dequeue();
    check("enqueue works after dequeue (circular)", fullQ.enqueue(500) == true);
    check("size is MAX_SIZE again", fullQ.size() == MAX_SIZE);
    check("contains the new ID", fullQ.contains(500));

    Queue r;
    r.enqueue(10);
    r.enqueue(20);
    r.enqueue(30);
    check("remove middle patient returns true", r.remove(20) == true);
    check("removed patient is gone", r.contains(20) == false);
    check("size after remove is 2", r.size() == 2);
    check("order kept: front is 10", r.front() == 10);
    check("order kept: first out is 10", r.dequeue() == 10);
    check("order kept: second out is 30", r.dequeue() == 30);
    check("remove missing patient returns false", r.remove(999) == false);

    Queue r2;
    r2.enqueue(1);
    r2.enqueue(2);
    r2.enqueue(3);
    check("remove first patient", r2.remove(1) == true && r2.front() == 2);
    check("remove last patient", r2.remove(3) == true && r2.size() == 1);

    cout << "\nPassed: " << passed << "  Failed: " << failed << endl;
    return 0;
}