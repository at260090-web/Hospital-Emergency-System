#include <iostream>
#include <cassert>
#include "TriageManager.h"
using namespace std;

static Patient mk(int id, const char* name, int age, Priority pr)
{
    Patient p;
    p.caseID = id; p.name = name; p.age = age; p.priority = pr;
    p.arrivalTime = "10:00"; p.status = PatientStatus::Waiting;
    return p;
}

int main()
{
    TriageManager t;
    Patient p, arr[50];
    PriorityChange h[20];
    Observation o[20];

    cout << "Empty system\n";
    assert(t.callNext(p) != "");
    assert(t.undoLastChange() == "Nothing to undo.");
    assert(!t.nextPatient(p));
    assert(t.removePatient(1) != "" && t.completePatient(1) != "");

    cout << "Register + validation\n";
    assert(t.registerPatient(mk(101, "Ahmed", 35, Priority::High)) == "");
    assert(t.registerPatient(mk(102, "Sara", 28, Priority::Medium)) == "");
    assert(t.registerPatient(mk(103, "Omar", 40, Priority::Low)) == "");
    assert(t.registerPatient(mk(104, "Nour", 32, Priority::High)) == "");
    assert(t.registerPatient(mk(101, "Dup", 20, Priority::Low)) != "");
    assert(t.registerPatient(mk(-5, "Bad", 20, Priority::Low)) != "");
    assert(t.registerPatient(mk(200, "", 20, Priority::Low)) != "");
    assert(t.registerPatient(mk(201, "Old", 500, Priority::Low)) != "");
    assert(t.totalPatients() == 4);
    assert(t.waitingCount(Priority::High) == 2 && t.waitingCount(Priority::Medium) == 1 && t.waitingCount(Priority::Low) == 1);

    cout << "Waiting order: High FIFO, then Medium, then Low\n";
    assert(t.waitingPatients(arr, 50) == 4);
    assert(arr[0].caseID == 101 && arr[1].caseID == 104 && arr[2].caseID == 102 && arr[3].caseID == 103);
    assert(t.nextPatient(p) && p.caseID == 101);

    cout << "Change priority + history + undo\n";
    assert(t.changePriority(103, Priority::Low) != "");           // same priority
    assert(t.changePriority(999, Priority::High) != "");          // missing case
    assert(t.changePriority(103, Priority::High) == "");
    assert(t.historyPosition(103) == 1 && t.historyPosition(999) == -1);
    assert(t.waitingPatients(arr, 50) == 4 && arr[2].caseID == 103);   // joined High queue after 104
    assert(t.historyList(h, 20, false) == 1 && h[0].caseID == 103);
    assert(t.undoLastChange() == "");
    assert(t.getPatient(103, p) && p.priority == Priority::Low);
    assert(t.undoLastChange() == "Nothing to undo.");

    cout << "Sorted history\n";
    assert(t.changePriority(103, Priority::Medium) == "");
    assert(t.changePriority(102, Priority::High) == "");
    assert(t.historyList(h, 20, true) == 2);
    assert((int)h[0].newPriority <= (int)h[1].newPriority);

    cout << "Call next / complete\n";
    assert(t.callNext(p) == "" && p.caseID == 101 && p.status == PatientStatus::InService);
    assert(t.changePriority(101, Priority::Low) != "");           // not waiting anymore
    assert(t.completePatient(104) != "");                          // still waiting
    assert(t.completePatient(101) == "");
    assert(t.getPatient(101, p) && p.status == PatientStatus::Completed);

    cout << "Undo of a stale change is dropped\n";
    assert(t.callNext(p) == "" && p.caseID == 104);
    assert(t.undoLastChange() == "");                              // 102 goes back to Medium
    assert(t.getPatient(102, p) && p.priority == Priority::Medium);
    assert(t.callNext(p) == "" && p.caseID == 103);                // Medium queue: 103 joined first
    assert(t.undoLastChange() != "");                              // 103 was already called: dropped
    assert(t.undoLastChange() == "Nothing to undo.");
    cout << "Observations\n";
    assert(t.addObservation(101, "Stable", "2026-12-12") == "");
    assert(t.addObservation(101, "Fever", "2026-12-12") == "");
    assert(t.addObservation(999, "x", "d") != "");
    assert(t.addObservation(101, "", "d") != "");
    assert(t.observationList(o, 20) == 2 && o[0].observationID == 1 && o[1].observationID == 2);
    assert(t.removeObservation(1) == "" && t.removeObservation(1) != "");
    assert(t.observationList(o, 20) == 1);

    cout << "Remove patient removes queue entry and observations\n";
    assert(t.removePatient(101) == "");
    assert(t.observationList(o, 20) == 0);
    assert(!t.getPatient(101, p));
    int before = t.waitingPatients(arr, 50);
    assert(t.removePatient(102) == "");
    assert(t.waitingPatients(arr, 50) == before - 1);

    cout << "Queue full\n";
    TriageManager big;
    for (int i = 1; i <= 100; i++) assert(big.registerPatient(mk(i, "P", 20, Priority::Low)) == "");
    assert(big.registerPatient(mk(101, "P", 20, Priority::Low)) != "");
    assert(big.totalPatients() == 100);

    cout << "ALL TESTS PASSED\n";
    return 0;
}
