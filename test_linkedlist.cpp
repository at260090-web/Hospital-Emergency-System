#include <iostream>
#include "LinkedList.h"
using namespace std;

int main() {
    LinkedList list;
    Observation o, found;
    Observation arr[50];


    o.observationID = 1;
    o.caseID = 101;
    o.note = "Patient is waiting";
    o.date = "2/12/2026";
    cout << "Add Observation 1: " << list.insert(o) << endl;


    o.observationID = 2;
    o.caseID = 102;
    o.note = "Needs blood test";
    cout << "Add Observation 2: " << list.insert(o) << endl;


    o.observationID = 3;
    o.caseID = 101;
    o.note = "Patient was called";
    cout << "Add Observation 3: " << list.insert(o) << endl;


    cout << "Add Observation 3 again: " << list.insert(o) << endl;

    cout << "Size: " << list.size() << endl;

    if (list.search(1, found))
        cout << "Search 1: Found - " << found.note << endl;
    else
        cout << "Search 1: Not found" << endl;

    cout << "Contains 2: " << list.contains(2) << endl;
    cout << "Contains 99: " << list.contains(99) << endl;


    int n = list.getAll(arr, 50);
    cout << "All Observations: " << n << endl;
    for (int i = 0; i < n; i++)
        cout << arr[i].observationID << " - case " << arr[i].caseID << " - " << arr[i].note << endl;


    cout << "Observations for Case 101: " << list.getByPatient(101, arr, 50) << endl;


    cout << "Delete Observation 2: " << list.remove(2) << endl;

    cout << "Size: " << list.size() << endl;


    cout << "Is empty: " << list.isEmpty() << endl;
    cout << "deleted obseration for caseID101:  " << list.removeByCaseID(101) << endl;
    cout << "is empty: " << list.isEmpty() << endl;

    return 0;
}