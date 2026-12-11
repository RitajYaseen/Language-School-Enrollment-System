#pragma once
#include <iostream>
#include <string>
using namespace std;
#include "queue.h"

struct LanguageClass {
    int id = 0;
    string language;
    string level;
    string instructor;
    int capacity = 0;
    int enrolled = 0;
    Queue waiting;
    LanguageClass* next = nullptr;
};

struct Enrollment {
    int learnerID = 0;
    int classID = 0;
    Enrollment* next = nullptr;
};

LanguageClass* classHead = nullptr;
int classCount = 0;
Enrollment* enrollHead = nullptr;
int enrollCount = 0;


void insertClass(int id, string language, string level, string instructor, int capacity) {
    LanguageClass* newNode = new LanguageClass;
    newNode->id = id;
    newNode->language = language;
    newNode->level = level;
    newNode->instructor = instructor;
    newNode->capacity = capacity;
    newNode->enrolled = 0;
    newNode->next = nullptr;

    if (classHead == nullptr) {
        classHead = newNode;
    }
    else {
        LanguageClass* temp = classHead;
        while (temp->next != nullptr)
            temp = temp->next;
        temp->next = newNode;
    }
    classCount++;
}

LanguageClass* searchClass(int id) {
    LanguageClass* temp = classHead;
    while (temp != nullptr) {
        if (temp->id == id)
            return temp;
        temp = temp->next;
    }
    return nullptr;
}

bool deleteClass(int id) {
    if (classHead == nullptr)
        return false;

    if (classHead->id == id) {
        LanguageClass* temp = classHead;
        classHead = classHead->next;
        delete temp;
        classCount--;
        return true;
    }

    LanguageClass* prev = classHead;
    LanguageClass* curr = classHead->next;
    while (curr != nullptr) {
        if (curr->id == id) {
            prev->next = curr->next;
            delete curr;
            classCount--;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

void removeFromAllQueues(int learnerID) {
    LanguageClass* temp = classHead;
    while (temp != nullptr) {
        removeFromQueue(temp->waiting, learnerID);
        temp = temp->next;
    }
}

void displayClasses() {
    if (classHead == nullptr) {
        cout << "no classes yet" << endl;
        return;
    }
    LanguageClass* temp = classHead;
    while (temp != nullptr) {
        cout << "class " << temp->id << " | " << temp->language << " | " << temp->level
            << " | instructor : " << temp->instructor
            << " | seats : " << temp->enrolled << "/" << temp->capacity
            << " | waiting : " << queueSize(temp->waiting) << endl;
        temp = temp->next;
    }
    cout << "total classes : " << classCount << endl;
}

void deleteClassList() {
    while (classHead != nullptr) {
        LanguageClass* temp = classHead;
        classHead = classHead->next;
        delete temp;
    }
    classCount = 0;
}


void insertEnrollment(int learnerID, int classID) {
    Enrollment* newNode = new Enrollment;
    newNode->learnerID = learnerID;
    newNode->classID = classID;
    newNode->next = enrollHead;     
    enrollHead = newNode;
    enrollCount++;
}

bool isEnrolled(int learnerID, int classID) {
    Enrollment* temp = enrollHead;
    while (temp != nullptr) {
        if (temp->learnerID == learnerID && temp->classID == classID)
            return true;
        temp = temp->next;
    }
    return false;
}

bool deleteEnrollment(int learnerID, int classID) {
    Enrollment* prev = nullptr;
    Enrollment* curr = enrollHead;
    while (curr != nullptr) {
        if (curr->learnerID == learnerID && curr->classID == classID) {
            if (prev == nullptr)
                enrollHead = curr->next;
            else
                prev->next = curr->next;
            delete curr;
            enrollCount--;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

bool hasActiveEnrollments(int learnerID) {
    Enrollment* temp = enrollHead;
    while (temp != nullptr) {
        if (temp->learnerID == learnerID)
            return true;
        temp = temp->next;
    }
    return false;
}

bool hasClassEnrollments(int classID) {
    Enrollment* temp = enrollHead;
    while (temp != nullptr) {
        if (temp->classID == classID)
            return true;
        temp = temp->next;
    }
    return false;
}

void displayEnrollments() {
    if (enrollHead == nullptr) {
        cout << "no enrollments yet" << endl;
        return;
    }
    Enrollment* temp = enrollHead;
    while (temp != nullptr) {
        cout << "learner " << temp->learnerID << " -> class " << temp->classID << endl;
        temp = temp->next;
    }
    cout << "total enrollments : " << enrollCount << endl;
}

void deleteEnrollmentList() {
    while (enrollHead != nullptr) {
        Enrollment* temp = enrollHead;
        enrollHead = enrollHead->next;
        delete temp;
    }
    enrollCount = 0;
}