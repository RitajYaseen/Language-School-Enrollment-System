# Language School Enrollment System

**Course:** CS212 – Data Structures (Fall 2026–2027)
**Project idea:** #98 – Language School Enrollment
**Language:** C++ (all data structures implemented manually, no STL containers)

## Team

| Member | University ID | Responsibility |
|---|---|---|
| [nour eldin wael] | [200076269] | [stack.h / stack.cpp] |
| [ammar mohamed emara] | [200067961] | [queue.h / queue.cpp] |
| [ahmed mohamed darwish] | [200078453] | [bst.h / bst.cpp] |
| [hala ahmed abdelkarim] | [200065589] | [linkedlist.h / linkedlist.cpp] |
| [mahmoud ahmed haggag] | [200067626] | [sorting + test cases] |
| [ritaj ayman hafez] | [200069067] | [main.cpp + enrollment] |

**Registered practical section:** [crn : 7200]

---

## 1. About the project

A console, menu-driven application for a language school. The school manages
learners and language classes. When a class is full, new learners go to a
waiting list. Cancelling a seat lets the next learner in the line take it.
The last enrollment action can be undone.

## 2. Data structures and their roles

| Structure | Where | Role in the system |
|---|---|---|
| **Stack** (linked) | `stack.h/.cpp` – `ActionStack` | Undo history. The last enrollment action is the first one undone (LIFO). |
| **Queue** (linked) | `queue.h/.cpp` – `WaitingQueue` | Waiting list of a full class, first come first served (FIFO). Each class has its own queue. |
| **Linked List** (singly) | `linkedlist.h/.cpp` – `ClassList`, `EnrollmentList` | Class records (each node also holds its waiting queue) and the enrollment records (learner → class). |
| **BST** | `bst.h/.cpp` – `LearnerBST` | Learner records, searched by unique learner ID. Inorder and preorder traversal. |
| **Bubble Sort** | `sorting.h/.cpp` | Displays learners sorted by name (the BST is ordered by ID, so a copy is sorted). |

How they work together: `enrollment.cpp` uses all of them in one workflow.
Enrolling checks the BST (learner exists) and the class list (class exists
and has a seat), then adds a record to the enrollment list and updates the
seat count. If the class is full, the learner is added to that class's queue
instead. Every action is pushed on the stack so it can be undone.

## 3. Project files

```
CS212_Language_School/
├── README.md
├── Source_Code/
│   ├── main.cpp           menus and input validation
│   ├── DataModels.h       Learner, LanguageClass, Action, Enrollment structs
│   ├── SystemData.h       extern declarations of the shared structures
│   ├── stack.h / .cpp
│   ├── queue.h / .cpp
│   ├── bst.h / .cpp
│   ├── linkedlist.h / .cpp
│   ├── sorting.h / .cpp
│   └── enrollment.h / .cpp   enroll, cancel, transfer, waiting list, undo
├── Report/                project report (PDF or DOCX)
├── Screenshots/           labeled screenshots
└── Tests/                 test cases and results
```

## 4. Setup

You need a C++ compiler that supports C++11 or newer. No other libraries
or dependencies are required.

- **Windows:** install MinGW-w64 (g++), or Visual Studio with the
  "Desktop development with C++" workload.
- **Linux / macOS:** install g++ (`sudo apt install g++` on Ubuntu, or
  Xcode Command Line Tools on macOS).

Check that it works:

```
g++ --version
```

## 5. Compile

Open a terminal inside the `Source_Code` folder and run:

```
g++ -std=c++11 *.cpp -o app
```

**Visual Studio:** create an empty C++ Console project, add all `.h` and
`.cpp` files from `Source_Code`, then build (Ctrl+Shift+B).

## 6. Run

```
./app          (Linux / macOS)
app.exe        (Windows)
```

The program starts at the main menu. There is no input file; all data is
entered through the menus and is kept in memory only (it is lost when the
program exits).

## 7. How to use

### Main menu

```
1. Learners
2. Classes
3. Enrollment
4. Undo last enrollment action
0. Exit
```

### Learners menu

| Option | What it does |
|---|---|
| 1. Add | Insert a learner (ID, name, age, phone). Duplicate IDs are rejected. |
| 2. Delete | Delete a learner. Refused while the learner is still enrolled. |
| 3. Search | Find a learner by ID. |
| 4. Update | Change name, age and phone (the ID never changes). |
| 5. Display by ID | Inorder traversal (ascending IDs). |
| 6. Display tree | Preorder traversal. |
| 7. Display by name | Bubble Sort on a copy of the learners. |

### Classes menu

| Option | What it does |
|---|---|
| 1. Add | Insert a class (ID, language, level, instructor, capacity). |
| 2. Delete | Delete a class. Refused while it has enrolled or waiting learners. |
| 3. Search | Find a class by ID. |
| 4. Update | Edit class data. Capacity cannot go below the enrolled count. |
| 5. Display | Show all classes with seats used and waiting count. |

### Enrollment menu

| Option | What it does |
|---|---|
| 1. Enroll learner | Takes a seat, or joins the waiting list if the class is full. |
| 2. Cancel enrollment / leave waiting list | Frees the seat, or removes the learner from the queue. |
| 3. Transfer learner | Moves a learner to another class. Refused if the new class has no seat. |
| 4. Process waiting list | Moves the first waiting learner into the class when a seat is free. |
| 5. View waiting list | Shows who is next and the whole queue. |
| 6. Display enrollments | Lists all learner → class records. |

### Undo (main menu, option 4)

Undoes the last enrollment action: enroll, join waiting list, cancel,
leave waiting list, transfer, or promote from the waiting list. Adding,
deleting or editing learners and classes is not undoable, and deleting a
learner or class clears the undo history.

## 8. The two project-specific scenarios

**Scenario 1 – Full class and waiting list**

1. Add a class with capacity 1, and learners 10, 20, 30.
2. Enroll 10 (gets the seat), enroll 20 and 30 (go to the waiting list).
3. Cancel learner 10's enrollment.
4. Process the waiting list: learner 20 gets the seat (first come, first served).
5. Undo: learner 20 goes back to the front of the waiting list.

**Scenario 2 – Transfer between classes**

1. Add two classes, enroll a learner in the first.
2. Transfer the learner to the second class (seat counts of both classes update).
3. Try transferring to a full class: it is refused and nothing changes.
4. Undo: the learner returns to the first class.

## 9. Input validation

| Input | Accepted |
|---|---|
| Menu choice | A whole number inside the menu range; letters and empty input are rejected |
| IDs | Whole number from 1 to 999999999 |
| Age | 4 to 100 |
| Phone | 8 to 15 digits only |
| Capacity | 1 to 100 |
| Names, language, level, instructor | Cannot be empty |

Other handled cases: duplicate IDs, missing learner or class, empty
structures, full classes, deleting records that are still in use, and
undo with an empty history.

## 10. Time complexity (summary)

| Operation | Complexity |
|---|---|
| Stack push / pop / top | O(1) |
| Queue enqueue / dequeue / front | O(1) |
| Queue contains / remove by ID | O(n) |
| BST search / insert / delete | O(log n) average, O(n) worst case |
| BST traversal | O(n) |
| Linked list search / delete | O(n) |
| Bubble Sort | O(n²) |

## 11. Known limitations

- Data is stored in memory only and is lost when the program exits.
- The BST is not balanced, so sorted input makes it slow (O(n)).
- Bubble Sort is O(n²); fine for a school-sized list, slow for very large data.
- Undo covers enrollment actions only, and the history is cleared when a learner or class is deleted.
- Undoing "leave waiting list" puts the learner at the end of the line, not the old position.
- Sorting by name is case sensitive (uppercase letters come before lowercase).

