#include <iostream>
#include <cstddef>
#include "queue.h"
using namespace std;

WaitingQueue::WaitingQueue() {
    frontNode = NULL;
    rearNode = NULL;
    count = 0;}
WaitingQueue::~WaitingQueue() {
    int temp;
    while (dequeue(temp)) {
    } }
void WaitingQueue::enqueue(int learnerID) {
    Node* newNode = new Node;
    newNode->learnerID = learnerID;
    newNode->next = NULL;
    if (isEmpty()) {
        frontNode = newNode;
        rearNode = newNode;
    } else {
        rearNode->next = newNode;
        rearNode = newNode;}
    count++;}
bool WaitingQueue::dequeue(int& learnerID) {
    if (isEmpty())
        return false;
    
    Node* temp = frontNode;
    learnerID = temp->learnerID;
    frontNode = frontNode->next;
    if (frontNode == NULL)
        rearNode = NULL;
    delete temp;
    count--;
    return true;
}

bool WaitingQueue::front(int& learnerID) {
    if (isEmpty())
        return false;

    learnerID = frontNode->learnerID;
    return true;
}

bool WaitingQueue::isEmpty() {
    return frontNode == NULL;
}

int WaitingQueue::size() {
    return count;
}

bool WaitingQueue::contains(int learnerID) {
    Node* current = frontNode;
    while (current != NULL) {
        if (current->learnerID == learnerID)
            return true;
        current = current->next;
    }
    return false;
}

bool WaitingQueue::removeByID(int learnerID) {
    Node* current = frontNode;
    Node* previous = NULL;

    while (current != NULL && current->learnerID != learnerID) {
        previous = current;
        current = current->next;
    }

    if (current == NULL)
        return false;

    if (previous == NULL)
        frontNode = current->next;
    else
        previous->next = current->next;

    if (current == rearNode)
        rearNode = previous;

    delete current;
    count--;
    return true;
}

void WaitingQueue::displayQueue() {
    if (isEmpty()) {
        cout << "The waiting list is empty." << endl;
        return;
    }

    Node* current = frontNode;
    int position = 1;
    while (current != NULL) {
        cout << position << ". Learner ID: " << current->learnerID << endl;
        current = current->next;
        position++;
    }
}