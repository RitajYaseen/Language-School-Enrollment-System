#include <iostream>
#include <cstddef>
#include "linkedlist.h"
using namespace std;

ClassList::ClassList() {
    head = NULL;
    count = 0;
}
ClassList::~ClassList() {
    while (head != NULL) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}
bool ClassList::insert(LanguageClass newClass) {
    if (search(newClass.classID) != NULL)
        return false;

    Node* newNode = new Node;
    newNode->data = newClass;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    }
    else {
        Node* current = head;
        while (current->next != NULL)
            current = current->next;
        current->next = newNode;
    }
    count++;
    return true;
}
bool ClassList::remove(int classID) {
    Node* current = head;
    Node* previous = NULL;

    while (current != NULL && current->data.classID != classID) {
        previous = current;
        current = current->next;
    }

    if (current == NULL)
        return false;

    if (previous == NULL)
        head = current->next;
    else
        previous->next = current->next;

    delete current;
    count--;
    return true;
}

LanguageClass* ClassList::search(int classID) {
    Node* current = head;
    while (current != NULL) {
        if (current->data.classID == classID)
            return &current->data;
        current = current->next;
    }
    return NULL;
}

bool ClassList::update(int classID, string language, string level,
    string instructor, int capacity) {
    LanguageClass* c = search(classID);
    if (c == NULL || capacity < c->enrolledCount)
        return false;

    c->language = language;
    c->level = level;
    c->instructor = instructor;
    c->capacity = capacity;
    return true;
}

WaitingQueue* ClassList::getWaitingList(int classID) {
    Node* current = head;
    while (current != NULL) {
        if (current->data.classID == classID)
            return &current->waitingList;
        current = current->next;
    }
    return NULL;
}
void ClassList::removeFromAllWaitingLists(int learnerID) {
    Node* current = head;
    while (current != NULL) {
        current->waitingList.removeByID(learnerID);
        current = current->next;
    }
}
void ClassList::display() {
    if (isEmpty()) {
        cout << "no classes yet" << endl;
        return;
    }
    Node* current = head;
    while (current != NULL) {
        LanguageClass c = current->data;
        cout << "class " << c.classID << " | " << c.language << " | " << c.level
            << " | instructor: " << c.instructor
            << " | seats : " << c.enrolledCount << "/" << c.capacity
            << " | waiting : " << current->waitingList.size() << endl;
        current = current->next;
    }
    cout << "total classes: " << count << endl;
}
bool ClassList::isEmpty() {
    return head == NULL;
}

int ClassList::size() {
    return count;
}

EnrollmentList::EnrollmentList() {
    head = NULL;
    count = 0;
}

EnrollmentList::~EnrollmentList() {
    while (head != NULL) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}
bool EnrollmentList::insert(int learnerID, int classID) {
    if (search(learnerID, classID))
        return false;

    Node* newNode = new Node;
    newNode->data.learnerID = learnerID;
    newNode->data.classID = classID;
    newNode->next = head;
    head = newNode;
    count++;
    return true;
}

bool EnrollmentList::remove(int learnerID, int classID) {
    Node* current = head;
    Node* previous = NULL;

    while (current != NULL &&
        !(current->data.learnerID == learnerID && current->data.classID == classID)) {
        previous = current;
        current = current->next;
    }

    if (current == NULL)
        return false;
    if (previous == NULL)
        head = current->next;
    else
        previous->next = current->next;
    delete current;
    count--;
    return true;
}

bool EnrollmentList::search(int learnerID, int classID) {
    Node* current = head;
    while (current != NULL) {
        if (current->data.learnerID == learnerID && current->data.classID == classID)
            return true;
        current = current->next;
    }
    return false;
}
bool EnrollmentList::hasLearner(int learnerID) {
    Node* current = head;
    while (current != NULL) {
        if (current->data.learnerID == learnerID)
            return true;
        current = current->next;
    }
    return false;
}

bool EnrollmentList::hasClass(int classID) {
    Node* current = head;
    while (current != NULL) {
        if (current->data.classID == classID)
            return true;
        current = current->next;
    }
    return false;
}
void EnrollmentList::display() {
    if (isEmpty()) {
        cout << "nno enrollments yet" << endl;
        return;
    }

    Node* current = head;
    while (current != NULL) {
        cout << "learner " << current->data.learnerID
            << " -> Class " << current->data.classID << endl;
        current = current->next;
    }
    cout << "total enrollments: " << count << endl;
}

bool EnrollmentList::isEmpty() {
    return head == NULL;
}
int EnrollmentList::size() {
    return count;
}