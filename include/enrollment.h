#pragma once
#include <iostream>
#include <string>
using namespace std;
#include "stack.h"
#include "bst.h"
#include "linkedlist.h"

void saveAction(int learnerID, string type, int oldClassID, int newClassID) {
    Action a;
    a.learnerID = learnerID;
    a.actionType = type;
    a.oldClassID = oldClassID;
    a.newClassID = newClassID;
    if (isStackFull())
        removeOldest();
    push(a);
}

bool addSeat(int learnerID, int classID) {
    LanguageClass* c = searchClass(classID);
    if (c == nullptr || c->enrolled >= c->capacity)
        return false;
    if (isEnrolled(learnerID, classID))
        return false;
    insertEnrollment(learnerID, classID);
    c->enrolled++;
    return true;
}

bool freeSeat(int learnerID, int classID) {
    LanguageClass* c = searchClass(classID);
    if (c == nullptr || !deleteEnrollment(learnerID, classID))
        return false;
    c->enrolled--;
    return true;
}

void moveToFront(Queue& q, int learnerID) {
    int others = queueSize(q);
    enqueue(q, learnerID);
    for (int k = 0; k < others; k++)
        enqueue(q, dequeue(q));
}

void enrollLearner(int learnerID, int classID) {
    if (searchLearner(root, learnerID) == nullptr) {
        cout << "learner not found" << endl;
        return;
    }
    LanguageClass* c = searchClass(classID);
    if (c == nullptr) {
        cout << "class not found" << endl;
        return;
    }
    if (isEnrolled(learnerID, classID)) {
        cout << "learner is already enrolled in this class" << endl;
        return;
    }
    if (inQueue(c->waiting, learnerID)) {
        cout << "learner is already on the waiting list" << endl;
        return;
    }

    if (isQueueEmpty(c->waiting) && c->enrolled < c->capacity) {
        addSeat(learnerID, classID);
        saveAction(learnerID, "ENROLL", -1, classID);
        cout << "enrolled successfully" << endl;
    }
    else if (isQueueFull(c->waiting)) {
        cout << "the waiting list of this class is full (" << qn << " learners)" << endl;
    }
    else {
        enqueue(c->waiting, learnerID);
        saveAction(learnerID, "WAITLIST", -1, classID);
        cout << "no seat available now so it's Added to the waiting list" << endl;
    }
}

void cancelEnrollment(int learnerID, int classID) {
    LanguageClass* c = searchClass(classID);
    if (c != nullptr && freeSeat(learnerID, classID)) {
        saveAction(learnerID, "CANCEL", classID, -1);
        cout << "enrollment cancelled" << endl;
    }
    else if (c != nullptr && removeFromQueue(c->waiting, learnerID)) {
        saveAction(learnerID, "LEAVEWAIT", classID, -1);
        cout << "removed from the waiting list" << endl;
    }
    else {
        cout << "no enrollment or waiting request found" << endl;
    }
}

void transferLearner(int learnerID, int oldClassID, int newClassID) {
    if (!isEnrolled(learnerID, oldClassID)) {
        cout << "learner is not enrolled in the old class" << endl;
        return;
    }
    LanguageClass* newClass = searchClass(newClassID);
    if (newClass == nullptr) {
        cout << "new class not found" << endl;
        return;
    }
    if (isEnrolled(learnerID, newClassID)) {
        cout << "learner is already enrolled in the new class" << endl;
        return;
    }
    if (newClass->enrolled >= newClass->capacity || !isQueueEmpty(newClass->waiting)) {
        cout << "no seat available in the new class transfer cancelled" << endl;
        return;
    }

    addSeat(learnerID, newClassID);
    freeSeat(learnerID, oldClassID);
    saveAction(learnerID, "TRANSFER", oldClassID, newClassID);
    cout << "transferred successfully" << endl;
}

void processWaitingList(int classID) {
    LanguageClass* c = searchClass(classID);
    if (c == nullptr) {
        cout << "class not found" << endl;
        return;
    }
    if (isQueueEmpty(c->waiting)) {
        cout << "the waiting list is empty" << endl;
        return;
    }
    if (c->enrolled >= c->capacity) {
        cout << "the class is still full" << endl;
        return;
    }

    int learnerID = dequeue(c->waiting);
    addSeat(learnerID, classID);
    saveAction(learnerID, "PROMOTE", -1, classID);
    cout << "learner " << learnerID << " moved from the waiting list to the class" << endl;
}

void undoLastAction() {
    if (isStackEmpty()) {
        cout << "nothing to undo" << endl;
        return;
    }

    Action a = pop();
    bool done = false;

    if (a.actionType == "ENROLL") {
        done = freeSeat(a.learnerID, a.newClassID);
    }
    else if (a.actionType == "WAITLIST") {
        LanguageClass* c = searchClass(a.newClassID);
        done = c != nullptr && removeFromQueue(c->waiting, a.learnerID);
    }
    else if (a.actionType == "CANCEL") {
        done = addSeat(a.learnerID, a.oldClassID);
    }
    else if (a.actionType == "LEAVEWAIT") {
        LanguageClass* c = searchClass(a.oldClassID);
        if (c != nullptr && !isQueueFull(c->waiting)) {
            enqueue(c->waiting, a.learnerID);   
            done = true;
        }
    }
    else if (a.actionType == "TRANSFER") {
        if (addSeat(a.learnerID, a.oldClassID))
            done = freeSeat(a.learnerID, a.newClassID);
    }
    else if (a.actionType == "PROMOTE") {
        LanguageClass* c = searchClass(a.newClassID);
        if (c != nullptr && !isQueueFull(c->waiting) && freeSeat(a.learnerID, a.newClassID)) {
            moveToFront(c->waiting, a.learnerID);
            done = true;
        }
    }

    if (done)
        cout << "undone : " << a.actionType << " for learner " << a.learnerID << endl;
    else
        cout << "cannot undo " << a.actionType << " (no free seat or record changed)" << endl;
}

void viewWaitingList(int classID) {
    LanguageClass* c = searchClass(classID);
    if (c == nullptr) {
        cout << "class not found" << endl;
        return;
    }
    if (!isQueueEmpty(c->waiting))
        cout << "next in line : learner " << peek(c->waiting)
        << " | waiting: " << queueSize(c->waiting) << endl;
    displayQueue(c->waiting);
}