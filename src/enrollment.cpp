#include <iostream>
#include <cstddef>
#include "enrollment.h"
#include "SystemData.h"
using namespace std;

static void saveAction(int learnerID, string type, int oldClassID, int newClassID) {
    Action action;
    action.learnerID = learnerID;
    action.actionType = type;
    action.oldClassID = oldClassID;
    action.newClassID = newClassID;
    history.push(action);
}
static bool addSeat(int learnerID, int classID) {
    LanguageClass* c = classes.search(classID);
    if (c == NULL || c->enrolledCount >= c->capacity)
        return false;
    if (!enrollments.insert(learnerID, classID))
        return false;
    c->enrolledCount++;
    return true;
}
static bool freeSeat(int learnerID, int classID) {
    LanguageClass* c = classes.search(classID);
    if (c == NULL || !enrollments.remove(learnerID, classID))
        return false;
    c->enrolledCount--;
    return true;
}
static void returnToFront(WaitingQueue* queue, int learnerID) {
    int others = queue->size();
    queue->enqueue(learnerID);
    for (int i = 0; i < others; i++) {
        int id;
        queue->dequeue(id);
        queue->enqueue(id);
    }
}

bool enrollLearner(int learnerID, int classID) {
    if (learners.search(learnerID) == NULL) {
        cout << "learner aint found" << endl;
        return false;
    }
    LanguageClass* c = classes.search(classID);
    if (c == NULL) {
        cout << "class not found" << endl;
        return false;
    }
    if (isEnrolled(learnerID, classID)) {
        cout << "learner is already enrolled in this class" << endl;
        return false;
    }
    WaitingQueue* queue = classes.getWaitingList(classID);
    if (queue->contains(learnerID)) {
        cout << "learner is already on the waiting list" << endl;
        return false;
    }
    if (queue->isEmpty() && addSeat(learnerID, classID)) {
        saveAction(learnerID, "ENROLL", -1, classID);
        cout << "enrolled successfullyy" << endl;
    } else {
        queue->enqueue(learnerID);
        saveAction(learnerID, "WAITLIST", -1, classID);
        cout << "no seat available now so youre Added to the waiting list" << endl;
    }
    return true;
}

bool cancelEnrollment(int learnerID, int classID) {
    if (freeSeat(learnerID, classID)) {
        saveAction(learnerID, "CANCEL", classID, -1);
        cout << "enrollment cancelled" << endl;
        return true;
    }
    WaitingQueue* queue = classes.getWaitingList(classID);
    if (queue != NULL && queue->removeByID(learnerID)) {
        saveAction(learnerID, "LEAVEWAIT", classID, -1);
        cout << "removed from the waiting list" << endl;
        return true;
    }
    cout << "no enrollment or waiting request found" << endl;
    return false;
}
bool transferLearner(int learnerID, int oldClassID, int newClassID) {
    if (!isEnrolled(learnerID, oldClassID)) {
        cout << "learner is not enrolled in the old class" << endl;
        return false;
    }
    LanguageClass* newClass = classes.search(newClassID);
    if (newClass == NULL) {
        cout << "new class isnt found" << endl;
        return false;
    }
    if (isEnrolled(learnerID, newClassID)) {
        cout << "learner is already enrolled in the new class" << endl;
        return false;
    }
    if (newClass->enrolledCount >= newClass->capacity ||
        !classes.getWaitingList(newClassID)->isEmpty()) {
        cout << "no seat available in the new class so the transfer got cancelled" << endl;
        return false;
    }
    addSeat(learnerID, newClassID);
    freeSeat(learnerID, oldClassID);
    saveAction(learnerID, "TRANSFER", oldClassID, newClassID);
    cout << "transferred successfully" << endl;
    return true;
}
bool processWaitingList(int classID) {
    LanguageClass* c = classes.search(classID);
    if (c == NULL) {
        cout << "class not found" << endl;
        return false;
    }
    WaitingQueue* queue = classes.getWaitingList(classID);
    if (queue->isEmpty()) {
        cout << "the waiting list is empty" << endl;
        return false;
    }
    if (c->enrolledCount >= c->capacity) {
        cout << "the class is still full" << endl;
        return false;
    }
    int learnerID;
    queue->dequeue(learnerID);
    addSeat(learnerID, classID);
    saveAction(learnerID, "PROMOTE", -1, classID);
    cout << "learner " << learnerID << " moved from the waiting list to the classs" << endl;
    return true;
}

bool undoLastAction() {
    Action action;
    if (!history.pop(action)) {
        cout << "there's nothing to undo" << endl;
        return false;
    }
    bool done = false;

    if (action.actionType == "ENROLL") {
        done = freeSeat(action.learnerID, action.newClassID);
    } else if (action.actionType == "WAITLIST") {
        WaitingQueue* queue = classes.getWaitingList(action.newClassID);
        done = queue != NULL && queue->removeByID(action.learnerID);
    }
    else if (action.actionType == "CANCEL") {
        done = addSeat(action.learnerID, action.oldClassID);
    } else if (action.actionType == "LEAVEWAIT") {
        WaitingQueue* queue = classes.getWaitingList(action.oldClassID);
        if (queue != NULL) {
            queue->enqueue(action.learnerID);   // returns to the end of the line
            done = true;
        }
    }
    else if (action.actionType == "TRANSFER") {
        if (addSeat(action.learnerID, action.oldClassID))
            done = freeSeat(action.learnerID, action.newClassID);
    }
    else if (action.actionType == "PROMOTE") {
        if (freeSeat(action.learnerID, action.newClassID)) {
            returnToFront(classes.getWaitingList(action.newClassID), action.learnerID);
            done = true;
        }
    }
    if (done)
        cout << "unndone : " << action.actionType << " for learner " << action.learnerID << endl;
    else
        cout << "cannot undo " << action.actionType << "(no free seat or record changed)" << endl;

    return done;
}

bool isEnrolled(int learnerID, int classID) {
    return enrollments.search(learnerID, classID);
}
void viewWaitingList(int classID) {
    WaitingQueue* queue = classes.getWaitingList(classID);
    if (queue == NULL) {
        cout << "class not found" << endl;
        return;
    }
    int next;
    if (queue->front(next))
        cout << "next in line : learner " << next << "   waiting: " << queue->size() << endl;
    queue->displayQueue();
}

void displayEnrollments() {
    enrollments.display();
}
bool hasActiveEnrollments(int learnerID) {
    return enrollments.hasLearner(learnerID);
}
bool hasClassEnrollments(int classID) {
    return enrollments.hasClass(classID);
}