#include <iostream>
#include <sstream>
#include <cstddef>
#include <cstdlib>
#include "SystemData.h"
#include "enrollment.h"
#include "sorting.h"
using namespace std;

LearnerBST learners;
ClassList classes;
EnrollmentList enrollments;
ActionStack history;

string readText(string message) {
    string text;
    while (true) {
        cout << message;
        if (!getline(cin, text))
            exit(0);
        if (text.find_first_not_of(" \t\r") != string::npos)
            return text;
        cout << "this field cant be empty" << endl;
    }
}

int readNumber(string message, int minValue, int maxValue) {
    while (true) {
        stringstream input(readText(message));
        int number;
        char extra;
        if (input >> number && !(input >> extra) &&
            number >= minValue && number <= maxValue)
            return number;
        cout << "enter a number from " << minValue << " to " << maxValue << "." << endl;
    }
}
int readID(string message) {
    return readNumber(message, 1, 999999999);
}

string readPhone() {
    while (true) {
        string phone = readText("phone : ");
        if (phone.length() >= 8 && phone.length() <= 15 &&
            phone.find_first_not_of("0123456789") == string::npos)
            return phone;
        cout << "phone must be 8 to 15 digits" << endl;
    }
}
void clearHistory() {
    Action temp;
    while (history.pop(temp)) {
    }
}
void addLearner() {
    Learner l;
    l.id = readID("Learner ID: ");
    if (learners.search(l.id) != NULL) {
        cout << "this id already exists" << endl;
        return;
    }
    l.name = readText("name: ");
    l.age = readNumber("age : ", 4, 100);
    l.phone = readPhone();
    learners.insert(l);
    cout << "learner added" << endl;
}

void deleteLearner() {
    int id = readID("learner id : ");
    if (learners.search(id) == NULL) {
        cout << "learner not found" << endl;
        return;
    }
    if (hasActiveEnrollments(id)) {
        cout << "cancel the learner's enrollments first" << endl;
        return;
    }
    classes.removeFromAllWaitingLists(id);
    learners.remove(id);
    clearHistory();
    cout << "learner deleted, undo history cleared" << endl;
}
void searchLearner() {
    Learner* l = learners.search(readID("learner id:: "));
    if (l == NULL)
        cout << "learner not found" << endl;
    else
        cout << "name : " << l->name << " | age : " << l->age << " | phone: " << l->phone << endl;
}
void updateLearner() {
    int id = readID("learner id : ");
    if (learners.search(id) == NULL) {
        cout << "learner not found" << endl;
        return;
    }
    string name = readText("new name : ");
    int age = readNumber("new age : ", 4, 100);
    string phone = readPhone();
    learners.update(id, name, age, phone);
    cout << "learner updated " << endl;
}
void learnerMenu() {
    int choice;
    do {
        cout << "\n---learners ---\n"
            << "1. Add\n2. Delete\n3. Search\n4. Update\n"
            << "5. Display by ID \n6. Display tree \n"
            << "7. Display by name \n0. Back\n";
        choice = readNumber("Choice: ", 0, 7);
        switch (choice) {
        case 1: addLearner(); break;
        case 2: deleteLearner(); break;
        case 3: searchLearner(); break;
        case 4: updateLearner(); break;
        case 5: learners.displayInorder(); break;
        case 6: learners.displayPreorder(); break;
        case 7: displayLearnersByName(learners); break;
        }
    } while (choice != 0);
}
void addClass() {
    LanguageClass c;
    c.classID = readID("class id: ");
    if (classes.search(c.classID) != NULL) {
        cout << "this id already exists" << endl;
        return;
    }
    c.language = readText("language : ");
    c.level = readText("level: ");
    c.instructor = readText("instructor: ");
    c.capacity = readNumber("capacity : ", 1, 100);
    c.enrolledCount = 0;
    classes.insert(c);
    cout << "class added" << endl;
}
void deleteClass() {
    int id = readID("class id : ");
    if (classes.search(id) == NULL) {
        cout << "class not found" << endl;
        return;
    }
    if (hasClassEnrollments(id) || !classes.getWaitingList(id)->isEmpty()) {
        cout << "the class still has enrolled or waiting learners" << endl;
        return;
    }
    classes.remove(id);
    clearHistory();
    cout << "class deleted, undo history cleared" << endl;
}
void searchClass() {
    LanguageClass* c = classes.search(readID("class id: "));
    if (c == NULL)
        cout << "class isnt found" << endl;
    else
        cout << c->language << " | " << c->level << " | instructor : " << c->instructor
        << " | seats : " << c->enrolledCount << "/" << c->capacity << endl;
}
void updateClass() {
    int id = readID("class id:");
    LanguageClass* c = classes.search(id);
    if (c == NULL) {
        cout << "class not found" << endl;
        return;
    }
    string language = readText("Nnew language : ");
    string level = readText("new level : ");
    string instructor = readText("new instructor : ");
    int capacity = readNumber("new capacity : ", 1, 100);
    if (classes.update(id, language, level, instructor, capacity))
        cout << "class updated" << endl;
    else
        cout << "capacity cannot be less than the enrolled learners" << endl;
}

void classMenu() {
    int choice;
    do {
        cout << "\n--- classes ---\n"
            << "1. Add\n2. Delete\n3. Search\n4. Update\n5. Display\n0. Back\n";
        choice = readNumber("choice: ", 0, 5);
        switch (choice) {
        case 1: addClass(); break;
        case 2: deleteClass(); break;
        case 3: searchClass(); break;
        case 4: updateClass(); break;
        case 5: classes.display(); break;
        }
    } while (choice != 0);
}
void enrollmentMenu() {
    int choice;
    do {
        cout << "\n--- enrollment ---\n"
            << "1. Enroll learner\n2. Cancel enrollment / leave waiting list\n"
            << "3. Transfer learner\n4. Process waiting list\n"
            << "5. View waiting list\n6. Display enrollments\n0. Back\n";
        choice = readNumber("choice: ", 0, 6);
        if (choice >= 1 && choice <= 3) {
            int learnerID = readID("learner id : ");
            if (choice == 1) {
                enrollLearner(learnerID, readID("class id: "));
            } else if (choice == 2) {
                cancelEnrollment(learnerID, readID("class id : "));
            } else {
                int oldID = readID("old class id: ");
                int newID = readID("new class id : ");
                transferLearner(learnerID, oldID, newID);
            }
        } else if (choice == 4) {
            processWaitingList(readID("class id: "));
        } else if (choice == 5) {
            viewWaitingList(readID("class id : "));
        }
        else if (choice == 6) {
            displayEnrollments();
        }
    } while (choice != 0);
}
void undoMenu() {
    Action last;
    if (history.top(last))
        cout << "Last action: " << last.actionType << " (learner " << last.learnerID
        << ") | Actions saved: " << history.size() << endl;
    undoLastAction();
}
int main() {
    int choice;
    do {
        cout << "\n===== language School enrollment =====\n"
            << "1. Learners\n2. Classes\n3. Enrollment\n4. Undo last enrollment action\n0. Exit\n";
        choice = readNumber("choice: ", 0, 4);
        switch (choice) {
        case 1: learnerMenu(); break;
        case 2: classMenu(); break;
        case 3: enrollmentMenu(); break;
        case 4: undoMenu(); break;
        }
    } while (choice != 0);
    cout << "goodbyeee" << endl;
    return 0;
}