#include <iostream>
#include "Models.h"
#include "ObservationList.h"
using namespace std;

int main() {
    ObservationList list;
    Observation o, arr[50];

    o.observationID = 1;
    o.caseID = 101;
    o.note = "Patient is waiting";
    o.date = "2026-12-02";
    list.insert(o);

    o.observationID = 2;
    o.caseID = 102;
    o.note = "Needs blood test";
    list.insert(o);

    o.observationID = 3;
    o.caseID = 101;
    o.note = "Patient was called";
    list.insert(o);

    cout << "Size: " << list.size() << endl;

    int n = list.getAll(arr, 50);
    cout << "All Observations: " << n << endl;
    for (int i = 0; i < n; i++)
        cout << arr[i].observationID << " - case " << arr[i].caseID << " - " << arr[i].note << endl;

    cout << "Delete Observation 2: " << list.remove(2) << endl;
    cout << "Delete Observation 99: " << list.remove(99) << endl;
    cout << "Size: " << list.size() << endl;

    list.removeByCaseID(101);
    cout << "Size after removing case 101: " << list.size() << endl;

    return 0;
}
