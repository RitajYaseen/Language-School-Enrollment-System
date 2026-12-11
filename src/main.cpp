#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

#include "stack.h"
#include "queue.h"
#include "bst.h"
#include "linkedlist.h"
#include "sorting.h"
#include "enrollment.h"


string readText(string message) {
    string text;
    while (true) {
        cout << message;
        if (!getline(cin, text))
            exit(0);        
        if (text.find_first_not_of(" \t\r") != string::npos)
            return text;
        cout << "this field cannot be empty" << endl;
    }
}

int readNumber(string message, int minValue, int maxValue) {
    while (true) {
        string text = readText(message);
        int number = 0;
        bool ok = (text.length() <= 9);     
        for (int i = 0; ok && i < (int)text.length(); i++) {
            if (text[i] < '0' || text[i] > '9')
                ok = false;
            else
                number = number * 10 + (text[i] - '0');
        }
        if (ok && number >= minValue && number <= maxValue)
            return number;
        cout << "enter a number from " << minValue << " to " << maxValue << endl;
    }
}

int readID(string message) {
    return readNumber(message, 1, 999999999);
}

string readPhone() {
    while (true) {
        string phone = readText("phone: ");
        bool ok = (phone.length() == 11);
        for (int i = 0; i < (int)phone.length(); i++) {
            if (phone[i] < '0' || phone[i] > '9')
                ok = false;
        }
        if (ok)
            return phone;
        cout << "phone must be 11 digits" << endl;
    }
}


void addLearner() {
    if (learnerCount == maxLearners) {
        cout << "learner list is full (" << maxLearners << " learners)" << endl;
        return;
    }
    int id = readID("learner id : ");
    if (searchLearner(root, id) != nullptr) {
        cout << "this id already exists" << endl;
        return;
    }
    string name = readText("name: ");
    int age = readNumber("age: ", 4, 100);
    string phone = readPhone();
    root = insertLearner(root, id, name, age, phone);
    learnerCount++;
    cout << "learner added" << endl;
}

void removeLearner() {
    int id = readID("learner id : ");
    if (searchLearner(root, id) == nullptr) {
        cout << "learner not found" << endl;
        return;
    }
    if (hasActiveEnrollments(id)) {
        cout << "cancel the learner's enrollments first" << endl;
        return;
    }
    removeFromAllQueues(id);
    root = deleteLearner(root, id);
    learnerCount--;
    clearStack();       
    cout << "learner deleted, Undo history cleared" << endl;
}

void findLearner() {
    Node* p = searchLearner(root, readID("learner id: "));
    if (p == nullptr)
        cout << "learner not found" << endl;
    else
        cout << "name : " << p->name << " | age: " << p->age << " | phone: " << p->phone << endl;
}

void updateLearner() {
    Node* p = searchLearner(root, readID("learner id: "));
    if (p == nullptr) {
        cout << "learner not found" << endl;
        return;
    }
    string name = readText("new name: ");
    int age = readNumber("new age: ", 4, 100);
    string phone = readPhone();
    p->name = name;
    p->age = age;
    p->phone = phone;
    cout << "learner updated" << endl;
}

void showInorder() {
    if (root == nullptr) {
        cout << "no learners yet" << endl;
        return;
    }
    inorder(root);
    cout << "total learners : " << learnerCount << endl;
}

void showPreorder() {
    if (root == nullptr) {
        cout << "no learners yet" << endl;
        return;
    }
    preorder(root);
    cout << "total learners : " << learnerCount << endl;
}

void learnerMenu() {
    int choice;
    do {
        cout << "\n--- Learners ---\n"
            << "1. Add\n2. Delete\n3. Search\n4. Update\n"
            << "5. Display by ID \n6. Display tree (preorder)\n"
            << "7. Display by name \n0. Back\n";
        choice = readNumber("Choice: ", 0, 7);
        switch (choice) {
        case 1: addLearner(); break;
        case 2: removeLearner(); break;
        case 3: findLearner(); break;
        case 4: updateLearner(); break;
        case 5: showInorder(); break;
        case 6: showPreorder(); break;
        case 7: displaySortedByName(); break;
        }
    } while (choice != 0);
}


void addClass() {
    int id = readID("class id : ");
    if (searchClass(id) != nullptr) {
        cout << "this id already exists" << endl;
        return;
    }
    string language = readText("language : ");
    string level = readText("level : ");
    string instructor = readText("instructor : ");
    int capacity = readNumber("capacity : ", 1, 100);
    insertClass(id, language, level, instructor, capacity);
    cout << "class added" << endl;
}

void removeClass() {
    int id = readID("class id : ");
    LanguageClass* c = searchClass(id);
    if (c == nullptr) {
        cout << "class not found" << endl;
        return;
    }
    if (hasClassEnrollments(id) || !isQueueEmpty(c->waiting)) {
        cout << "the class still has enrolled or waiting learners" << endl;
        return;
    }
    deleteClass(id);
    clearStack();
    cout << "class deleted so Undo history cleared" << endl;
}

void findClass() {
    LanguageClass* c = searchClass(readID("class id : "));
    if (c == nullptr)
        cout << "class not found" << endl;
    else
        cout << c->language << " | " << c->level << " | instructor: " << c->instructor
        << " | seats: " << c->enrolled << "/" << c->capacity << endl;
}

void updateClass() {
    LanguageClass* c = searchClass(readID("class id : "));
    if (c == nullptr) {
        cout << "class not found" << endl;
        return;
    }
    string language = readText("new language: ");
    string level = readText("new level: ");
    string instructor = readText("nrw instructor: ");
    int capacity = readNumber("new capacity : ", 1, 100);
    if (capacity < c->enrolled) {
        cout << "capacity cannot be less than the enrolled learners" << endl;
        return;
    }
    c->language = language;
    c->level = level;
    c->instructor = instructor;
    c->capacity = capacity;
    cout << "class updated" << endl;
}

void classMenu() {
    int choice;
    do {
        cout << "\n--- classes ---\n"
            << "1. Add\n2. Delete\n3. Search\n4. Update\n5. Display\n0. Back\n";
        choice = readNumber("Choice: ", 0, 5);
        switch (choice) {
        case 1: addClass(); break;
        case 2: removeClass(); break;
        case 3: findClass(); break;
        case 4: updateClass(); break;
        case 5: displayClasses(); break;
        }
    } while (choice != 0);
}


void enrollmentMenu() {
    int choice;
    do {
        cout << "\n--- nnrollment ---\n"
            << "1. enroll learner\n2. cancel enrollment / leave waiting list\n"
            << "3. transfer learner\n4. process waiting list\n"
            << "5. view waiting list\n6. display enrollments\n0. back\n";
        choice = readNumber("Choice: ", 0, 6);
        if (choice >= 1 && choice <= 3) {
            int learnerID = readID("learner id: ");
            if (choice == 1) {
                enrollLearner(learnerID, readID("class id: "));
            }
            else if (choice == 2) {
                cancelEnrollment(learnerID, readID("class id: "));
            }
            else {
                int oldID = readID("old class id : ");
                int newID = readID("new class id : ");
                transferLearner(learnerID, oldID, newID);
            }
        }
        else if (choice == 4) {
            processWaitingList(readID("class id: "));
        }
        else if (choice == 5) {
            viewWaitingList(readID("class id: "));
        }
        else if (choice == 6) {
            displayEnrollments();
        }
    } while (choice != 0);
}

void undoMenu() {
    if (!isStackEmpty()) {
        Action last = peekStack();
        cout << "last action: " << last.actionType << " (learner " << last.learnerID
            << ") | actions saved : " << stackSize() << endl;
    }
    undoLastAction();
}

int main() {
    int choice;
    do {
        cout << "\n===== language school enrollment =====\n"
            << "1. learners\n2. classes\n3. enrollment\n4. undo last enrollment action\n0. exit\n";
        choice = readNumber("Choice: ", 0, 4);
        switch (choice) {
        case 1: learnerMenu(); break;
        case 2: classMenu(); break;
        case 3: enrollmentMenu(); break;
        case 4: undoMenu(); break;
        }
    } while (choice != 0);

    deleteTree(root);
    root = nullptr;
    deleteClassList();
    deleteEnrollmentList();
    cout << "goodbyeee" << endl;
    return 0;
}