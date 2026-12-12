# Test Cases – Language School Enrollment System (CS212)

## Summary

| Category | Tests | Passed |
| --- | --- | --- |
| Normal operation | 12 | 12 |
| Empty structure | 1 | 1 |
| Boundary and single item | 1 | 1 |
| Invalid data | 10 | 10 |
| Integration | 5 | 5 |
| Algorithm and complexity | 1 | 1 |
| **Total** | **30** | **30** |

## Detailed Test Cases

| ID | Test | Input | Expected result | Actual result | Outcome |
| --- | --- | --- | --- | --- | --- |
| TC01 | Add a valid learner | Learners > Add: ID 10, Sara, age 20, phone 01012345678 | Learner is added | learner added | PASS |
| TC02 | Duplicate learner ID | Add learner 10 again | Rejected | this id already exists | PASS |
| TC03 | Search an existing learner | Learners > Search: ID 10 | Learner data is shown | name : Sara \| age: 20 \| phone: 01012345678 | PASS |
| TC04 | Search a learner that does not exist | Learners > Search: ID 99 (tree has learner 10) | Safe message | learner not found | PASS |
| TC05 | Update a learner, then search | Learners > Update: ID 10, Sarah, 21, 01199998888; then Search ID 10 | New data is saved and shown | learner updated name : Sarah \| age: 21 \| phone: 01199998888 | PASS |
| TC06 | Delete a learner who is not enrolled | Learners > Delete: ID 10; then Search ID 10 | Learner is removed from the tree | learner deleted, Undo history cleared learner not found | PASS |
| TC07 | Delete a learner who is enrolled | Learners > Delete: ID 10 (enrolled in class 1); then Search | Refused, learner still exists | cancel the learner's enrollments first name : Sara \| age: 20 \| phone: 01012345678 | PASS |
| TC08 | Display learners by ID (inorder) | Learners > Display by ID (tree built from 50, 30, 70) | IDs in ascending order: 30, 50, 70 | ID 30 (Sara) ID 50 (Omar) ID 70 (Ali) total learners : 3 | PASS |
| TC09 | Display the tree (preorder) | Learners > Display tree (tree built from 50, 30, 70) | Root first, then left, then right: 50, 30, 70 | ID 50 (Omar) ID 30 (Sara) ID 70 (Ali) total learners : 3 | PASS |
| TC10 | Bubble Sort: display learners by name | Learners 30 Sara, 10 Omar, 20 Ali, 40 Mona; Display by name | Alphabetical order: Ali, Mona, Omar, Sara | Ali (ID 20) Mona (ID 40) Omar (ID 10) Sara (ID 30) | PASS |
| TC11 | Undo with an empty stack | Main menu > Undo | Safe message | nothing to undo | PASS |
| TC12 | Undo an enrollment | Enroll 10 in class 1; Undo; Display enrollments and classes | Seat is freed, record removed | last action: ENROLL (learner 10) \| actions saved : 1 undone : ENROLL for learner 10 no enrollments yet class 1 \| English \| A1 \| instructor : Mr Ahmed \| seats : 0/2 \| waiting : 0 total classes : 1 | PASS |
| TC13 | Undo a cancellation | Enroll 10, Cancel 10; Undo; Display enrollments | Learner is enrolled again | last action: CANCEL (learner 10) \| actions saved : 2 undone : CANCEL for learner 10 learner 10 -> class 1 total enrollments : 1 | PASS |
| TC14 | Undo a transfer | Transfer 10 from class 1 to 2; Undo; Display enrollments and classes | Learner is back in class 1, seat counts restored | last action: TRANSFER (learner 10) \| actions saved : 2 undone : TRANSFER for learner 10 learner 10 -> class 1 total enrollments : 1 class 1 \| English \| A1 \| instructor : Mr Ahmed \| seats : 1/2 \| waiting : 0 class 2 \| French \| A1 \| instructor : Mr Ahmed \| seats : 0/2 \| waiting : 0 total classes : 2 | PASS |
| TC15 | Undo a promotion keeps the waiting order | Class 1: 10 enrolled, 20 and 30 waiting; Cancel 10; Process (20 promoted); Undo; View waiting list | 20 returns to the FRONT, then 30 | last action: PROMOTE (learner 20) \| actions saved : 5 undone : PROMOTE for learner 20 next in line : learner 20 \| waiting: 2 1learner id : 20 2learner id : 30 | PASS |
| TC16 | Enroll a learner in a class with a free seat | Enrollment > Enroll: learner 10, class 1; then Display enrollments | Learner gets a seat and the record is listed | enrolled successfully learner 10 -> class 1 total enrollments : 1 | PASS |
| TC17 | Enroll a learner that does not exist | Enroll: learner 99, class 1 | Rejected | learner not found | PASS |
| TC18 | Enroll in a class that does not exist | Enroll: learner 10, class 99 | Rejected | class not found | PASS |
| TC19 | Enroll twice in the same class | Enroll learner 10 in class 1 again | Rejected, no second record | learner is already enrolled in this class learner 10 -> class 1 total enrollments : 1 | PASS |
| TC20 | Class with capacity 1: second learner waits | Class 1 capacity 1; Enroll 10; Enroll 20 | Learner 20 goes to the queue | enrolled successfully no seat available now so it's Added to the waiting list | PASS |
| TC21 | Scenario 1: full class and waiting list (end to end) | Class 1 capacity 1. Enroll 10, 20, 30. View waiting list. Cancel 10. Process waiting list. View. Display enrollments and classes | 10 gets the seat, 20 and 30 wait, 20 is promoted first (FIFO) | enrolled successfully no seat available now so it's Added to the waiting list no seat available now so it's Added to the waiting list next in line : learner 20 \| waiting: 2 1learner id : 20 2learner id : 30 ... (5 more lines) total enrollments : 1 class 1 \| English \| A1 \| instructor : Mr Ahmed \| seats : 1/1 \| waiting : 1 total classes : 1 | PASS |
| TC22 | Transfer to a full class | Class 2 is full; Transfer learner 10 from class 1 to class 2; Display enrollments | Refused, learner stays in class 1 | no seat available in the new class transfer cancelled learner 20 -> class 2 learner 10 -> class 1 total enrollments : 2 | PASS |
| TC23 | Letters as a menu choice | Main menu: abc | Error, menu shown again | enter a number from 0 to 4 | PASS |
| TC24 | Add a valid class | Classes > Add: ID 1, English, A1, Mr Ahmed, capacity 2 | Class is added | class added | PASS |
| TC25 | Duplicate class ID | Add class 1 again | Rejected | this id already exists | PASS |
| TC26 | Search an existing class | Classes > Search: ID 1 | Class data and seats are shown | English \| A1 \| instructor: Mr Ahmed \| seats: 0/2 | PASS |
| TC27 | Update a class | Classes > Update: ID 1, English, B1, Ms Mona, capacity 5; then Search ID 1 | New class data is saved | class updated English \| B1 \| instructor: Ms Mona \| seats: 0/5 | PASS |
| TC28 | Delete a class with no learners | Classes > Delete: ID 1; then Search ID 1 | Class is removed from the list | class deleted so Undo history cleared class not found | PASS |
| TC29 | Delete a class that has enrolled learners | Classes > Delete: ID 1 | Refused | the class still has enrolled or waiting learners | PASS |
| TC30 | Display all classes | Classes > Display (class 1 with one learner, class 2 empty) | Both classes with seats and waiting counts | class 1 \| English \| A1 \| instructor : Mr Ahmed \| seats : 1/2 \| waiting : 0 class 2 \| French \| A1 \| instructor : Mr Ahmed \| seats : 0/1 \| waiting : 0 total classes : 2 | PASS |