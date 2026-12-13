#include <iostream>
#include <cassert>
#include "Stack.h"
using namespace std;

int main()
{
    Stack s;
    PriorityChange p, arr[10];

    cout << "Test 1: Empty stack\n";
    assert(s.isEmpty());
    assert(s.size() == 0);
    cout << "PASS\n\n";

    cout << "Test 2: Push three changes (including same patient twice)\n";
    PriorityChange a = {101, Priority::High, Priority::Medium};
    PriorityChange b = {102, Priority::Medium, Priority::Low};
    PriorityChange c = {101, Priority::Medium, Priority::Low};
    assert(s.push(a));
    assert(s.push(b));
    assert(s.push(c));
    assert(s.size() == 3);
    cout << "PASS - size is 3 because every change is stored\n\n";

    cout << "Test 3: Peek returns the latest change\n";
    assert(s.peek(p));
    assert(p.caseID == 101 && p.oldPriority == Priority::Medium && p.newPriority == Priority::Low);
    assert(s.size() == 3);
    cout << "PASS\n\n";

    cout << "Test 4: Search by ID\n";
    assert(s.search(101) == 1); // latest matching change is on top
    assert(s.search(102) == 2);
    assert(s.search(999) == -1);
    cout << "PASS\n\n";

    cout << "Test 5: getAll returns items from top to bottom\n";
    assert(s.getAll(arr, 10) == 3);
    assert(arr[0].caseID == 101 && arr[1].caseID == 102 && arr[2].caseID == 101);
    cout << "PASS\n\n";

    cout << "Test 6: Sorting by new priority\n";
    PriorityChange sorted[10];
    assert(s.sortByPriority(sorted, 10) == 3);
    cout << "PASS - sorted output shown above\n\n";

    cout << "Test 7: Pop follows LIFO\n";
    assert(s.pop(p) && p.caseID == 101 && p.oldPriority == Priority::Medium);
    assert(s.pop(p) && p.caseID == 102);
    assert(s.pop(p) && p.caseID == 101 && p.oldPriority == Priority::High);
    assert(s.isEmpty());
    assert(!s.pop(p));
    cout << "PASS - latest change was removed first\n\n";

    cout << "Test 8: Clear\n";
    s.push(a);
    s.clear();
    assert(s.isEmpty() && s.size() == 0);
    cout << "PASS\n\n";

    cout << "ALL TESTS PASSED\n";
    return 0;
}
