# Hospital Emergency System

**CS212 – Data Structures | Course Project**  
**Misr University for Science and Technology – Faculty of Information Technology**

## Team Members

| No. | Student Name | University ID | Responsibility |
| :--- | :--- | :--- | :--- |
| 1 | Ahmed Tariq | 200086252 | BST |
| 2 | Joumana Fakhry | 200085481 | Integration & Qt GUI |
| 3 | Omar Atef | 200075885 | Stack, Searching & Sorting |
| 4 | Omar Mahmoud | 200067803 | Queue |
| 5 | Zyad Yasser | 200076465 | Linked List |

## 1. Project Setup

### Prerequisites

* **C++ Compiler** supporting C++17 (e.g., MSVC, MinGW, or GCC)
* **Qt Framework (Qt Widgets)** installed and configured
* **Visual Studio** (configured with Qt VS Tools) or **Qt Creator**

### Project Structure

* `Source_Code/` — Manual C++ implementations of BST, Queue, Stack, Linked List, and `TriageManager`
* `Qt_UI/` — Graphical user interface files (`MainWindow.h`, `MainWindow.cpp`, `MainWindow.ui`)
* `Tests/` — Unit test files (`test_bst.cpp`, `test_queue.cpp`, `test_stack.cpp`, `test_linkedlist.cpp`, `test_manager.cpp`)
* `Screenshots/` — Screenshots demonstrating system execution
* `EmergencyTriage.vcxproj` — Visual Studio project file

## 2. How to Compile

### Option A: Using Visual Studio

1. Open `EmergencyTriage.vcxproj` in **Visual Studio**.
2. Ensure the **Qt Widgets** kit/version is linked in the project properties.
3. Select the build configuration (**Debug** or **Release**) and target platform (**x64**).
4. Press `Ctrl + Shift + B` (or go to **Build > Build Solution**) to compile the project.

### Option B: Using Command Line (`qmake` / `g++`)

```bash
qmake
make
```

## 3. How to Run

### From Visual Studio

* Press `F5` (Start Debugging) or `Ctrl + F5` (Start Without Debugging) after a successful build.

### From Executable

* Navigate to the output build directory (`x64/Debug/` or `x64/Release/`) and launch `EmergencyTriage.exe`.

## 4. How to Use Main Features

The Qt GUI provides four main pages accessible from the navigation panel:

### 1. Dashboard

* View real-time emergency department statistics: **Total Patients**, **High / Medium / Low Priority Counts**, **Waiting Patients**, **Next Patient**, and **Critical Alerts**.

### 2. Patients Management (BST & Linked List)

* **Register Patient:** Enter a unique `Case ID`, `Name`, `Age`, `Priority` (High, Medium, Low), and `Arrival Time`, then click **Register** to insert the patient into the BST and the corresponding priority Queue.
* **Search Patient:** Enter a `Case ID` to locate and display the patient's record.
* **Update Patient:** Select an existing patient record and modify their details.
* **Delete Patient:** Remove a patient record from the BST along with all associated medical observations.

### 3. Priority Management & History (Queue, Stack & Bubble Sort)

* **Call Next Patient:** Dequeues and calls the next waiting patient based on urgency order (**High → Medium → Low**, FIFO within each priority).
* **Change Priority:** Update a patient's urgency level; the change is automatically pushed onto the **Stack**.
* **Undo Change:** Pops the latest priority modification from the **Stack** and restores the patient's previous priority.
* **Complete Patient:** Marks the active patient's treatment as completed.
* **Priority History:** View all recorded priority changes, sorted by the new priority value using **Bubble Sort**.

### 4. Observations Management (Linked List)

* **Add Observation:** Enter an `Observation ID`, target `Case ID`, `Note`, and `Date` to append a medical observation to the Linked List.
* **Display Observations:** View all recorded medical observations.
* **Delete Observation:** Remove a specific observation by its `Observation ID`.