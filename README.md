# Language School Enrollment System

**Course:** CS212 – Data Structures (Fall 2026–2027)  
**Project Idea:** #98 – Language School Enrollment  
**Team Number:** 98  
**Registered Practical Section (CRN):** 7200  
**Language:** C++ (all data structures implemented manually, no STL containers)

---

## Team

| Member | University ID | Responsibility |
| :--- | :--- | :--- |
| Nour Eldin Wael | 200076269 | Stack (`stack.h`) – undo history |
| Ammar Mohamed Emara | 200067961 | Circular Queue (`queue.h`) & input validation |
| Ahmed Mohamed Darwish | 200078453 | Binary Search Tree (`BST.h`) – learners |
| Hala Ahmed Abdelkarim | 200065589 | Linked Lists (`linkedlist.h`) – classes & enrollments |
| Mahmoud Ahmed Haggag | 200067626 | Sorting (`sorting.h`) & test cases |
| Ritaj Ayman Hafez | 200069067 | Menus (`main.cpp`) & enrollment workflow (`enrollment.h`) |

---

## 1. About the Project

A console, menu-driven application for a language school. The school manages learners and language classes. When a class is full, new learners are placed on a waiting list. Cancelling a seat allows the next learner in line to be promoted into the class, and the last enrollment action can be undone.

---

## 2. Data Structures and Their Roles

| Structure | File | Role in the System |
| :--- | :--- | :--- |
| **Stack** (array, 10 places) | `include/stack.h` | Undo history. The last enrollment action is the first one undone (LIFO). |
| **Circular Queue** (array, 10 places) | `include/queue.h` | Waiting list of a full class, served first come, first served (FIFO). Each class has its own queue. |
| **Singly Linked List** | `include/linkedlist.h` | Stores class records (each node also holds its waiting queue) and enrollment records (`learner -> class`). |
| **Binary Search Tree (BST)** | `include/BST.h` | Stores learner records, searched by unique learner ID. Supports inorder and preorder traversal. |
| **Bubble Sort** | `include/sorting.h` | Displays learners sorted alphabetically by name (copies pointers from the BST so the tree stays ordered by ID). |

**How they work together:** `enrollment.h` connects all four structures in one workflow. Enrolling checks the BST (learner exists) and the class list (class exists and has a free seat), then adds a record to the enrollment list and updates the seat count. If the class is full, the learner is added to that class's waiting queue instead. Every enrollment action is pushed onto the stack so it can be undone.

---

## 3. Project Files

```text
Language-School-Enrollment-System/
├── README.md
├── CMakeLists.txt
├── TEST_CASES.md                      # Curated 30 most important test cases (TC01–TC30)
├── CS212_LanguageSchool_Report.pdf    # Full project report (includes all 86 test cases)
├── include/
│   ├── stack.h                        # Stack (undo history)
│   ├── queue.h                        # Circular queue (waiting list)
│   ├── BST.h                          # BST of learners
│   ├── linkedlist.h                   # Linked lists of classes and enrollments
│   ├── sorting.h                      # Bubble Sort by name
│   └── enrollment.h                   # Enroll, cancel, transfer, waiting list, undo
├── src/
│   └── main.cpp                       # Menus and input validation
└── screenshots/                       # Labeled execution screenshots
```

---

## 4. Setup

You need a C++ compiler that supports C++11/C++17. No external libraries or dependencies are required.

* **Windows:** Install **Visual Studio** (with the *"Desktop development with C++"* workload) or **MinGW-w64** (`g++`).
* **Linux / macOS:** Install `g++` (`sudo apt install g++` on Ubuntu, or Xcode Command Line Tools on macOS).

Verify your compiler:
```bash
g++ --version
```

---

## 5. Compile

### Option A: Visual Studio (Recommended)
1. Open **Visual Studio** → **Open a local folder** and select this repository folder.
2. Visual Studio automatically detects `CMakeLists.txt`.
3. Click **`▶ LanguageSchool.exe`** (or press `Ctrl + F5`) to build and run.

### Option B: CMake (Command Line)
From the root folder of the project:
```bash
cmake -B build
cmake --build build
```

### Option C: `g++` (Command Line)
From the root folder of the project:
```bash
g++ -std=c++11 -Iinclude src/main.cpp -o LanguageSchool
```

---

## 6. Run

* **Windows:** `LanguageSchool.exe` (or `.\build\LanguageSchool.exe` if built with CMake)
* **Linux / macOS:** `./LanguageSchool`

The program starts at the main menu. All data is entered through the menus and stored in memory while the program runs.

---

## 7. How to Use

### Main Menu
1. Learners
2. Classes
3. Enrollment
4. Undo last enrollment action
0. Exit

### Learners Menu
| Option | What It Does |
| :--- | :--- |
| 1. Add | Insert a learner (ID, name, age, phone). Duplicate IDs are rejected. |
| 2. Delete | Delete a learner. Refused while the learner is still enrolled. |
| 3. Search | Find a learner by ID. |
| 4. Update | Change name, age, and phone (ID never changes). |
| 5. Display by ID | Inorder BST traversal (ascending IDs). |
| 6. Display tree | Preorder BST traversal. |
| 7. Display by name | Bubble Sort on a copy of learner pointers. |

### Classes Menu
| Option | What It Does |
| :--- | :--- |
| 1. Add | Insert a class (ID, language, level, instructor, capacity). |
| 2. Delete | Delete a class. Refused while it has enrolled or waiting learners. |
| 3. Search | Find a class by ID. |
| 4. Update | Edit class data. Capacity cannot go below the enrolled count. |
| 5. Display | Show all classes with seats used and waiting count. |

### Enrollment Menu
| Option | What It Does |
| :--- | :--- |
| 1. Enroll learner | Takes a seat, or joins the waiting list if the class is full. |
| 2. Cancel enrollment / leave waiting list | Frees the seat, or removes the learner from the queue. |
| 3. Transfer learner | Moves a learner to another class. Refused if the new class has no seat. |
| 4. Process waiting list | Moves the first waiting learner into the class when a seat is free. |
| 5. View waiting list | Shows who is next in line and the whole queue. |
| 6. Display enrollments | Lists all `learner -> class` records. |

### Undo (Main Menu, Option 4)
Undoes the last enrollment action: `ENROLL`, `WAITLIST`, `CANCEL`, `LEAVEWAIT`, `TRANSFER`, or `PROMOTE`. Adding, deleting, or editing learners and classes is not undoable, and deleting a learner or class clears the undo history to keep records consistent.

---

## 8. Project-Specific Scenarios

### Scenario 1 – Full Class & Waiting List
1. Add a class with capacity `1`, and learners `10`, `20`, `30`.
2. Enroll `10` (gets the seat), then enroll `20` and `30` (join the waiting list).
3. Cancel learner `10`'s enrollment.
4. Process the waiting list: learner `20` gets the seat (FIFO).
5. Undo: learner `20` returns to the **front** of the waiting list.

### Scenario 2 – Transfer Between Classes
1. Add two classes and enroll a learner in the first.
2. Transfer the learner to the second class (seat counts of both classes update).
3. Attempt to transfer to a full class: refused, nothing changes.
4. Undo: the learner returns to the first class.

---

## 9. Input Validation

| Input | Accepted Rule |
| :--- | :--- |
| Menu choice | Whole number inside the menu range; letters and empty input are rejected |
| IDs | Whole number from `1` to `999999999` (unique) |
| Age | `4` to `100` |
| Phone | Exactly `11` digits (numbers only) |
| Capacity | `1` to `100` (and not below current enrolled count on update) |
| Learners in system | At most `100` |
| Waiting list per class | At most `10` learners |
| Undo history | Last `10` actions (oldest action is dropped when full) |
| Names, language, level, instructor | Cannot be empty or whitespace-only |

Other handled cases: duplicate IDs, missing learner/class, empty structures, full classes, full waiting list, full learner list, full undo history, deleting records that are still in use, and undo with an empty history.

---

## 10. Time Complexity Summary

| Operation | Complexity |
| :--- | :--- |
| Stack `push` / `pop` / `peek` | $O(1)$ |
| Stack when full (`removeOldest`) | $O(s)$, where $s \le 10$ |
| Queue `enqueue` / `dequeue` / `peek` | $O(1)$ |
| Queue search / remove by ID | $O(q)$, where $q \le 10$ |
| BST `search` / `insert` / `delete` | $O(\log n)$ average, $O(n)$ worst case |
| BST traversal | $O(n)$ |
| Linked list search / delete | $O(n)$ |
| Bubble Sort | $O(n^2)$ |

---

## 11. Testing & Screenshots

> **Note on Test Cases (86 Full Suite vs. 30 Key Highlights):**
> * **Full Test Suite (86/86 Passed):** All **86 test cases**—covering normal operations, empty structures, boundary values, invalid data, integration workflows, and algorithm/complexity checks—are documented in full in Section 6 of [`CS212_LanguageSchool_Report.pdf`](CS212_LanguageSchool_Report.pdf).
> * **GitHub Summary (30 Most Important Test Cases):** For quick review on GitHub, [`TEST_CASES.md`](TEST_CASES.md) highlights the **30 most important test cases** (`TC01`–`TC30`) covering every core feature, validation rule, undo action, and both project-specific scenarios.

All captured execution outputs are available in the `screenshots/` folder.

### Main Menu
![Main Menu](screenshots/01_main_menu.png)

### Scenario 1 – Cancel & Promote from Waiting List
![Scenario 1](screenshots/15_scenario1_cancel_process.png)

### Scenario 2 – Class Transfer
![Scenario 2](screenshots/18_scenario2_transfer_ok.png)

### Undo Promotion (LIFO Stack + Circular Queue)
![Undo Promotion](screenshots/20_undo_promote.png)

---

## 12. Known Limitations

* Data is stored in memory only and is lost when the program exits.
* The BST is not self-balancing, so inserting IDs in sorted order degrades search to $O(n)$.
* Bubble Sort is $O(n^2)$; suitable for a school-sized list, but slow for very large datasets.
* Stack and queues use fixed-size arrays (10 undo actions, 10 waiting learners per class, 100 learners max).
* Undo covers enrollment actions only, and history is cleared when a learner or class is deleted.
* Undoing "leave waiting list" places the learner at the end of the queue rather than their original position.
* Sorting by name is case-sensitive (uppercase letters sort before lowercase).