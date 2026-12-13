#include "BST.h"
#include <iostream>
using namespace std;

int main() {

    Node* root = NULL;

    cout << "========== BST TESTING ==========\n\n";

    // ==================================
    // TEST 1: INSERT
    // ==================================

    cout << "TEST 1: INSERT\n";

    Patient p1 = {50, "Ahmed", 20};
    Patient p2 = {30, "Omar", 21};
    Patient p3 = {70, "Ali", 22};
    Patient p4 = {20, "Mohamed", 19};
    Patient p5 = {40, "Youssef", 23};
    Patient p6 = {60, "Khaled", 24};
    Patient p7 = {80, "Mostafa", 25};

    root = insert(root, p1);
    root = insert(root, p2);
    root = insert(root, p3);
    root = insert(root, p4);
    root = insert(root, p5);
    root = insert(root, p6);
    root = insert(root, p7);

    cout << "7 Patients inserted successfully.\n\n";

    // ==================================
    // TEST 2: INORDER TRAVERSAL
    // ==================================

    cout << "TEST 2: INORDER TRAVERSAL\n";

    inorderTraversal(root);

    cout << "\nExpected IDs: 20 30 40 50 60 70 80\n\n";

    // ==================================
    // TEST 3: PREORDER TRAVERSAL
    // ==================================

    cout << "TEST 3: PREORDER TRAVERSAL\n";

    preorderTraversal(root);

    cout << "\nExpected IDs: 50 30 20 40 70 60 80\n\n";

    // ==================================
    // TEST 4: SEARCH
    // ==================================

    cout << "TEST 4: SEARCH\n";

    cout << "Search ID 40: "
         << (search(root, 40) ? "FOUND" : "NOT FOUND") << endl;

    cout << "Search ID 100: "
         << (search(root, 100) ? "FOUND" : "NOT FOUND") << endl;

    cout << endl;

    // ==================================
    // TEST 5: UPDATE
    // ==================================

    cout << "TEST 5: UPDATE\n";

    Patient updatedPatient = {40, "Ahmed Updated", 26};

    cout << "Update ID 40: "
         << (update(root, updatedPatient) ? "SUCCESS" : "FAILED")
         << endl;

    cout << "Update ID 100: "
         << (update(root, Patient{100, "Unknown", 30})
             ? "SUCCESS" : "FAILED")
         << endl;

    cout << "\nCheck updated patient:\n";

    inorderTraversal(root);

    cout << endl;

    // ==================================
    // TEST 6: DELETE LEAF NODE
    // ==================================

    cout << "TEST 6: DELETE LEAF NODE\n";

    root = delNode(root, 20);

    cout << "Deleted ID 20\n";

    cout << "Search ID 20: "
         << (search(root, 20) ? "FOUND" : "NOT FOUND")
         << "\n\n";

    // ==================================
    // TEST 7: DELETE NODE WITH ONE CHILD
    // ==================================

    cout << "TEST 7: DELETE NODE WITH ONE CHILD\n";

    root = delNode(root, 30);

    cout << "Deleted ID 30\n";

    cout << "Search ID 30: "
         << (search(root, 30) ? "FOUND" : "NOT FOUND")
         << "\n\n";

    // ==================================
    // TEST 8: DELETE NODE WITH TWO CHILDREN
    // ==================================

    cout << "TEST 8: DELETE NODE WITH TWO CHILDREN\n";

    root = delNode(root, 70);

    cout << "Deleted ID 70\n";

    cout << "Search ID 70: "
         << (search(root, 70) ? "FOUND" : "NOT FOUND")
         << "\n\n";

    // ==================================
    // TEST 9: FINAL TREE
    // ==================================

    cout << "TEST 9: FINAL INORDER TRAVERSAL\n";

    inorderTraversal(root);

    cout << "\nExpected IDs: 40 50 60 80\n\n";

    // ==================================
    // TEST 10: DELETE ROOT
    // ==================================

    cout << "TEST 10: DELETE ROOT\n";

    root = delNode(root, 50);

    cout << "Deleted root ID 50\n";

    cout << "Final Tree:\n";

    inorderTraversal(root);

    cout << "\nExpected IDs: 40 60 80\n";

    cout << "\n========== TESTING FINISHED ==========\n";

    return 0;
}
