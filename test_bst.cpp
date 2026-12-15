#include <iostream>
#include "Models.h"
#include "PatientBST.h"
using namespace std;

Patient mk(int id, const char* name, int age) {
    Patient p;
    p.caseID = id;
    p.name = name;
    p.age = age;
    p.priority = Priority::Low;
    p.arrivalTime = "10:00";
    p.status = PatientStatus::Waiting;
    return p;
}

void printTree(const PatientBST& tree) {
    Patient arr[100];
    int n = tree.getAllInorder(arr, 100);
    for (int i = 0; i < n; i++)
        cout << arr[i].caseID << " ";
    cout << endl;
}

int main() {
    PatientBST tree;
    Patient p;

    tree.insertPatient(mk(50, "Ahmed", 20));
    tree.insertPatient(mk(30, "Omar", 21));
    tree.insertPatient(mk(70, "Ali", 22));
    tree.insertPatient(mk(20, "Mohamed", 19));
    tree.insertPatient(mk(40, "Youssef", 23));
    tree.insertPatient(mk(60, "Khaled", 24));
    tree.insertPatient(mk(80, "Mostafa", 25));

    cout << "Inorder: ";
    printTree(tree);

    cout << "Search 40: " << tree.searchPatient(40) << endl;
    cout << "Search 100: " << tree.searchPatient(100) << endl;

    tree.updatePatient(mk(40, "Youssef Updated", 26));
    tree.getPatient(40, p);
    cout << "Patient 40 after update: " << p.name << ", " << p.age << endl;

    tree.removePatient(20);
    cout << "After deleting leaf 20: ";
    printTree(tree);

    tree.removePatient(30);
    cout << "After deleting 30 (one child): ";
    printTree(tree);

    tree.removePatient(70);
    cout << "After deleting 70 (two children): ";
    printTree(tree);

    tree.removePatient(50);
    cout << "After deleting root 50: ";
    printTree(tree);

    return 0;
}
