# Test Cases – Language School Enrollment System (CS212)

## Summary

| Category | Tests | Passed |
| --- | --- | --- |
| Normal operation | 13 | 13 |
| Empty structure | 9 | 9 |
| Boundary and single item | 20 | 20 |
| Invalid data | 22 | 22 |
| Integration | 15 | 15 |
| Algorithm and complexity | 7 | 7 |
| Total | 86 | 86 |

## Detailed Test Cases

| ID | Test | Input | Expected result | Actual result | Outcome |
| --- | --- | --- | --- | --- | --- |
| **Normal operation (TC01 - TC13)** | | | | | |
| TC01 | Add a valid learner | Learners > Add: ID 10, Sara, age 20, phone 01012345678 | Learner is added | learner added | PASS |
| TC02 | Search an existing learner | Learners > Search: ID 10 | Learner data is shown | name : Sara \| age: 20 \| phone: 01012345678 | PASS |
| TC03 | Update a learner, then search | Learners > Update: ID 10, Sarah, 21, 01199998888; then Search ID 10 | New data is saved and shown | learner updated name : Sarah \| age: 21 \| phone: 01199998888 | PASS |
| TC04 | Add a valid class | Classes > Add: ID 1, English, A1, Mr Ahmed, capacity 2 | Class is added | class added | PASS |
| TC05 | Search an existing class | Classes > Search: ID 1 | Class data and seats are shown | English \| A1 \| instructor: Mr Ahmed \| seats: 0/2 | PASS |
| TC06 | Update a class | Classes > Update: ID 1, English, B1, Ms Mona, capacity 5; then Search ID 1 | New class data is saved | class updated English \| B1 \| instructor: Ms Mona \| seats: 0/5 | PASS |
| TC07 | Enroll a learner in a class with a free seat | Enrollment > Enroll: learner 10, class 1; then Display enrollments | Learner gets a seat and the record is listed | enrolled successfully learner 10 -> class 1 total enrollments : 1 | PASS |
| TC08 | Cancel an enrollment | Enrollment > Cancel: learner 10, class 1; then Display enrollments | Seat is freed and the record is removed | enrollment cancelled no enrollments yet | PASS |
| TC09 | Delete a learner who is not enrolled | Learners > Delete: ID 10; then Search ID 10 | Learner is removed from the tree | learner deleted, Undo history cleared learner not found | PASS |
| TC10 | Delete a class with no learners | Classes > Delete: ID 1; then Search ID 1 | Class is removed from the list | class deleted so Undo history cleared class not found | PASS |
| TC11 | Display learners by ID (inorder) | Learners > Display by ID (tree built from 50, 30, 70) | IDs in ascending order: 30, 50, 70 | ID 30 (Sara) ID 50 (Omar) ID 70 (Ali) total learners : 3 | PASS |
| TC12 | Display the tree (preorder) | Learners > Display tree (tree built from 50, 30, 70) | Root first, then left, then right: 50, 30, 70 | ID 50 (Omar) ID 30 (Sara) ID 70 (Ali) total learners : 3 | PASS |
| TC13 | Display all classes | Classes > Display (class 1 with one learner, class 2 empty) | Both classes with seats and waiting counts | class 1 \| English \| A1 \| instructor : Mr Ahmed \| seats : 1/2 \| waiting : 0 class 2 \| French \| A1 \| instructor : Mr Ahmed \| seats : 0/1 \| waiting : 0 total classes : 2 | PASS |
| **Empty structure (TC14 - TC22)** | | | | | |
| TC14 | Display learners when the tree is empty | Learners > Display by ID | Safe message | no learners yet | PASS |
| TC15 | Display learners by name when empty | Learners > Display by name | Safe message, no crash | no learners yet | PASS |
| TC16 | Display classes when the list is empty | Classes > Display | Safe message | no classes yet | PASS |
| TC17 | Display enrollments when empty | Enrollment > Display enrollments | Safe message | no enrollments yet | PASS |
| TC18 | Undo with an empty stack | Main menu > Undo | Safe message | nothing to undo | PASS |
| TC19 | Search a learner in an empty tree | Learners > Search: ID 5 | Safe message | learner not found | PASS |
| TC20 | Delete a learner from an empty tree | Learners > Delete: ID 5 | Safe message | learner not found | PASS |
| TC21 | View an empty waiting list | Enrollment > View waiting list: class 1 | Safe message | the waiting list is empty | PASS |
| TC22 | Process an empty waiting list | Enrollment > Process waiting list: class 1 | Safe message | the waiting list is empty | PASS |
| **Boundary and single item (TC23 - TC42)** | | | | | |
| TC23 | Root-only tree: add one learner, delete it | Add learner 10; Display; Delete 10; Display | Tree becomes empty again | learner added ID 10 (Sara) total learners : 1 learner deleted, Undo history cleared no learners yet | PASS |
| TC24 | Delete the root that has two children | Tree 50, 30, 70, 20, 40, 60, 80; Delete 50; Display | Order stays correct, 50 is gone | learner deleted, Undo history cleared ID 20 (Mona) ID 30 (Sara) ID 40 (Karim) ID 60 (Dina) ID 70 (Ali) ID 80 (Hany) total learners : 6 | PASS |
| TC25 | Delete a leaf node | Tree 50, 30, 70; Delete 30; Display | Only 50 and 70 remain | learner deleted, Undo history cleared ID 50 (Omar) ID 70 (Ali) total learners : 2 | PASS |
| TC26 | Delete a node with one child | Tree 50, 30, 20; Delete 30; Display | Child 20 replaces 30 | learner deleted, Undo history cleared ID 20 (Ali) ID 50 (Omar) total learners : 2 | PASS |
| TC27 | Class with capacity 1: second learner waits | Class 1 capacity 1; Enroll 10; Enroll 20 | Learner 20 goes to the queue | enrolled successfully no seat available now so it's Added to the waiting list | PASS |
| TC28 | Waiting list with a single learner | Class 1 full with learner 20 waiting; View waiting list | Front = rear = learner 20 | next in line : learner 20 \| waiting: 1 1learner id : 20 | PASS |
| TC29 | Minimum age 4 is accepted | Add learner with age 4 | Accepted | learner added | PASS |
| TC30 | Age 3 is rejected, then valid age | Add learner: age 3, then 20 | Error shown, asked again | enter a number from 4 to 100 learner added | PASS |
| TC31 | Age 101 is rejected, maximum 100 accepted | Add learner: age 101, then 100 | Error shown, then 100 accepted | enter a number from 4 to 100 learner added | PASS |
| TC32 | Phone with exactly 11 digits is accepted | Add learner with phone 01234567890 | Accepted | learner added | PASS |
| TC33 | Phone with 10 digits is rejected | Add learner: phone 0123456789, then 01012345678 | Error shown, asked again | phone must be 11 digits learner added | PASS |
| TC34 | Phone with 12 digits is rejected | Add learner: phone 010123456789, then 01012345678 | Error shown, asked again | phone must be 11 digits learner added | PASS |
| TC35 | Capacity 0 is rejected, then 1 | Add class: capacity 0, then 1 | Error shown, then 1 accepted | enter a number from 1 to 100 class added | PASS |
| TC36 | Capacity 101 is rejected, maximum 100 accepted | Add class: capacity 101, then 100 | Error shown, then 100 accepted | enter a number from 1 to 100 class added | PASS |
| TC37 | ID 0 and ID 1000000000 rejected, 999999999 accepted | Add learner: ID 0, 1000000000, then 999999999 | Out-of-range IDs rejected | enter a number from 1 to 999999999 enter a number from 1 to 999999999 learner added | PASS |
| TC38 | Class capacity below enrolled count is refused | Class 1 (capacity 2) has 2 learners; Update capacity to 1 | Update refused | capacity cannot be less than the enrolled learners | PASS |
| TC39 | Class capacity equal to enrolled count is allowed | Same class; Update capacity to 2 | Update accepted | class updated | PASS |
| TC40 | Waiting list is full (10 learners per class) | Class 1 capacity 1: learner 1 has the seat, learners 2 to 11 wait; Enroll learner 12; View waiting list | Learner 12 is refused, the queue keeps its 10 learners | the waiting list of this class is full (10 learners) next in line : learner 2 \| waiting: 10 1learner id : 2 2learner id : 3 3learner id : 4 4learner id : 5 5learner id : 6 6learner id : 7 7learner id : 8 8learner id : 9 9learner id : 10 10learner id : 11 | PASS |
| TC41 | Learner list is full (100 learners) | Add 100 learners; Add one more | Refused before asking for data | learner list is full (100 learners) | PASS |
| TC42 | Undo history is full (10 actions) | 5 times Enroll and Cancel (10 actions); Enroll again; Undo | Oldest action is dropped, the stack keeps 10 | history is full, the oldest action is removed enrolled successfully last action: ENROLL (learner 10) \| actions saved : 10 undone : ENROLL for learner 10 | PASS |
| **Invalid data (TC43 - TC64)** | | | | | |
| TC43 | Letters as a menu choice | Main menu: abc | Error, menu shown again | enter a number from 0 to 4 | PASS |
| TC44 | Menu number out of range | Main menu: 9 | Error, menu shown again | enter a number from 0 to 4 | PASS |
| TC45 | Decimal number as a menu choice | Main menu: 1.5 | Error, menu shown again | enter a number from 0 to 4 | PASS |
| TC46 | Negative learner ID | Add learner: ID -5, then 5 | Error shown, asked again | enter a number from 1 to 999999999 learner added | PASS |
| TC47 | Empty name | Add learner: name empty, then Sara | Error shown, asked again | this field cannot be empty learner added | PASS |
| TC48 | Phone containing letters | Add learner: phone 0101abc5678, then 01012345678 | Error shown, asked again | phone must be 11 digits learner added | PASS |
| TC49 | Duplicate learner ID | Add learner 10 again | Rejected | this id already exists | PASS |
| TC50 | Duplicate class ID | Add class 1 again | Rejected | this id already exists | PASS |
| TC51 | Update a learner that does not exist | Learners > Update: ID 99 | Safe message | learner not found | PASS |
| TC52 | Update a class that does not exist | Classes > Update: ID 99 | Safe message | class not found | PASS |
| TC53 | Search a learner that does not exist | Learners > Search: ID 99 (tree has learner 10) | Safe message | learner not found | PASS |
| TC54 | Enroll a learner that does not exist | Enroll: learner 99, class 1 | Rejected | learner not found | PASS |
| TC55 | Enroll in a class that does not exist | Enroll: learner 10, class 99 | Rejected | class not found | PASS |
| TC56 | Enroll twice in the same class | Enroll learner 10 in class 1 again | Rejected, no second record | learner is already enrolled in this class learner 10 -> class 1 total enrollments : 1 | PASS |
| TC57 | Join the waiting list twice | Learner 20 (already waiting) enrolls in class 1 again | Rejected, queue has no duplicate | learner is already on the waiting list next in line : learner 20 \| waiting: 1 1learner id : 20 | PASS |
| TC58 | Delete a learner who is enrolled | Learners > Delete: ID 10 (enrolled in class 1); then Search | Refused, learner still exists | cancel the learner's enrollments first name : Sara \| age: 20 \| phone: 01012345678 | PASS |
| TC59 | Delete a class that has enrolled learners | Classes > Delete: ID 1 | Refused | the class still has enrolled or waiting learners | PASS |
| TC60 | Delete a class that has only waiting learners | Class 1: 10 enrolled, 20 waiting, 10 cancels; Delete class 1 | Refused because of the waiting learner | the class still has enrolled or waiting learners | PASS |
| TC61 | Cancel an enrollment that does not exist | Cancel: learner 10, class 1 (never enrolled) | Safe message | no enrollment or waiting request found | PASS |
| TC62 | Transfer from a class the learner is not in | Transfer: learner 10 from class 1 to class 2 | Rejected | learner is not enrolled in the old class | PASS |
| TC63 | Transfer to a full class | Class 2 is full; Transfer learner 10 from class 1 to class 2; Display enrollments | Refused, learner stays in class 1 | no seat available in the new class transfer cancelled learner 20 -> class 2 learner 10 -> class 1 total enrollments : 2 | PASS |
| TC64 | Process the waiting list while the class is full | Class 1 full with learner 20 waiting; Process waiting list | Refused, learner 20 keeps waiting | the class is still full next in line : learner 20 \| waiting: 1 1learner id : 20 | PASS |
| **Integration (TC65 - TC79)** | | | | | |
| TC65 | Scenario 1: full class and waiting list (end to end) | Class 1 capacity 1. Enroll 10, 20, 30. View waiting list. Cancel 10. Process waiting list. View. Display enrollments and classes | 10 gets the seat, 20 and 30 wait, 20 is promoted first (FIFO) | enrolled successfully no seat available now so it's Added to the waiting list no seat available now so it's Added to the waiting list next in line : learner 20 \| waiting: 2 1learner id : 20 2learner id : 30 ... (5 more lines) total enrollments : 1 class 1 \| English \| A1 \| instructor : Mr Ahmed \| seats : 1/1 \| waiting : 1 total classes : 1 | PASS |
| TC66 | Scenario 2: transfer between classes | Learner 10 in class 1; Transfer 10 from class 1 to class 2; Display enrollments and classes | Learner moves, both seat counts update | transferred successfully learner 10 -> class 2 total enrollments : 1 class 1 \| English \| A1 \| instructor : Mr Ahmed \| seats : 0/2 \| waiting : 0 class 2 \| French \| A1 \| instructor : Mr Ahmed \| seats : 1/2 \| waiting : 0 total classes : 2 | PASS |
| TC67 | New learner cannot jump ahead of the waiting list | Class 1: 10 enrolled, 20 waiting, 10 cancels (seat is free); Enroll 30; View waiting list | 30 waits behind 20 even though a seat is free | no seat available now so it's Added to the waiting list next in line : learner 20 \| waiting: 2 1learner id : 20 2learner id : 30 | PASS |
| TC68 | Undo an enrollment | Enroll 10 in class 1; Undo; Display enrollments and classes | Seat is freed, record removed | last action: ENROLL (learner 10) \| actions saved : 1 undone : ENROLL for learner 10 no enrollments yet class 1 \| English \| A1 \| instructor : Mr Ahmed \| seats : 0/2 \| waiting : 0 total classes : 1 | PASS |
| TC69 | Undo joining the waiting list | Learner 20 joins the waiting list; Undo; View waiting list | Learner 20 leaves the queue | last action: WAITLIST (learner 20) \| actions saved : 2 undone : WAITLIST for learner 20 the waiting list is empty | PASS |
| TC70 | Undo a cancellation | Enroll 10, Cancel 10; Undo; Display enrollments | Learner is enrolled again | last action: CANCEL (learner 10) \| actions saved : 2 undone : CANCEL for learner 10 learner 10 -> class 1 total enrollments : 1 | PASS |
| TC71 | Undo a transfer | Transfer 10 from class 1 to 2; Undo; Display enrollments and classes | Learner is back in class 1, seat counts restored | last action: TRANSFER (learner 10) \| actions saved : 2 undone : TRANSFER for learner 10 learner 10 -> class 1 total enrollments : 1 class 1 \| English \| A1 \| instructor : Mr Ahmed \| seats : 1/2 \| waiting : 0 class 2 \| French \| A1 \| instructor : Mr Ahmed \| seats : 0/2 \| waiting : 0 total classes : 2 | PASS |
| TC72 | Undo a promotion keeps the waiting order | Class 1: 10 enrolled, 20 and 30 waiting; Cancel 10; Process (20 promoted); Undo; View waiting list | 20 returns to the FRONT, then 30 | last action: PROMOTE (learner 20) \| actions saved : 5 undone : PROMOTE for learner 20 next in line : learner 20 \| waiting: 2 1learner id : 20 2learner id : 30 | PASS |
| TC73 | Undo leaving the waiting list | Class 1: 10 enrolled, 20 and 30 waiting; 20 leaves the list; Undo; View waiting list | 20 returns at the END of the line (documented limitation) | last action: LEAVEWAIT (learner 20) \| actions saved : 4 undone : LEAVEWAIT for learner 20 next in line : learner 30 \| waiting: 2 1learner id : 30 2learner id : 20 | PASS |
| TC74 | Undo works in LIFO order | Enroll 10, Cancel 10; Undo twice; Display enrollments | Cancel is undone first, then enroll | last action: CANCEL (learner 10) \| actions saved : 2 undone : CANCEL for learner 10 last action: ENROLL (learner 10) \| actions saved : 1 undone : ENROLL for learner 10 no enrollments yet | PASS |
| TC75 | Undo is refused when the seat is gone | Class 1 (cap 2): 10 and 20 enrolled, 10 cancels, capacity changed to 1; Undo | Safe message, nothing broken | last action: CANCEL (learner 10) \| actions saved : 3 cannot undo CANCEL (no free seat or record changed) learner 20 -> class 1 total enrollments : 1 | PASS |
| TC76 | Deleting a learner clears the undo history | Delete learner 20; Undo | No old action can break the data | nothing to undo | PASS |
| TC77 | Deleting a waiting learner removes them from the queue | Learner 20 is waiting; Delete learner 20; View waiting list | Queue and tree stay consistent | the waiting list is empty learner not found | PASS |
| TC78 | Updating a learner keeps the enrollment valid | Update learner 10's name; Display enrollments; Search 10 | Enrollment still points to learner 10 | learner 10 -> class 1 total enrollments : 1 name : Sarah \| age: 21 \| phone: 01199998888 | PASS |
| TC79 | Circular queue keeps the order after wrapping around | Class 1 capacity 1: 10 learners wait; three times Cancel and Process (queue front moves); Enroll 12 and 13; View waiting list | Learners 12 and 13 use the free places at the start of the array, order stays 5 to 13 | history is full, the oldest action is removed no seat available now so it's Added to the waiting list history is full, the oldest action is removed no seat available now so it's Added to the waiting list next in line : learner 5 \| waiting: 9 1learner id : 5 ... (5 more lines) 7learner id : 11 8learner id : 12 9learner id : 13 | PASS |
| **Algorithm and complexity (TC80 - TC86)** | | | | | |
| TC80 | Bubble Sort: display learners by name | Learners 30 Sara, 10 Omar, 20 Ali, 40 Mona; Display by name | Alphabetical order: Ali, Mona, Omar, Sara | Ali (ID 20) Mona (ID 40) Omar (ID 10) Sara (ID 30) | PASS |
| TC81 | Sorting does not change the BST order | Display by name, then Display by ID | The tree still lists 10, 20, 30, 40 | Ali (ID 20) Mona (ID 40) Omar (ID 10) Sara (ID 30) ID 10 (Omar) ID 20 (Ali) ID 30 (Sara) ID 40 (Mona) total learners : 4 | PASS |
| TC82 | Bubble Sort with one learner | One learner; Display by name | One line, no error | Sara (ID 10) | PASS |
| TC83 | Bubble Sort with equal names | Learners 10 Ali and 20 Ali; Display by name | Both shown, order kept | Ali (ID 10) Ali (ID 20) | PASS |
| TC84 | Bubble Sort is case sensitive (known limitation) | Learners 10 ali and 20 Zed; Display by name | Uppercase comes first: Zed, then ali | Zed (ID 20) ali (ID 10) | PASS |
| TC85 | BST search: found and not found | Tree 50, 30, 70, 20, 40, 60, 80; Search 60; Search 65 | 60 found, 65 not found | name : Dina \| age: 20 \| phone: 01012345678 learner not found | PASS |
| TC86 | BST built from sorted IDs (worst case shape) | Add IDs 1 to 10 in ascending order; Display by ID; Display tree | Both lists are correct and the preorder is the same as the inorder (the tree is a chain, O(n) search) | ID 1 (Name1) ID 2 (Name2) ID 3 (Name3) ID 4 (Name4) ID 5 (Name5) ID 6 (Name6) ... (13 more lines) ID 9 (Name9) ID 10 (Name10) total learners : 10 | PASS |
