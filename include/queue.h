#pragma once
#include <iostream>
using namespace std;

struct Queue {
    int arr[10];
    int front = -1;
    int rear = -1;
};

int qn = 10;

bool isQueueEmpty(Queue& q) {
    return q.front == -1;
}

bool isQueueFull(Queue& q) {
    return (q.rear + 1) % qn == q.front;
}

int queueSize(Queue& q) {
    if (isQueueEmpty(q))
        return 0;
    if (q.rear >= q.front)
        return q.rear - q.front + 1;
    return qn - q.front + q.rear + 1;
}

void enqueue(Queue& q, int val) {
    if (isQueueFull(q)) {
        cout << "queue is Full" << endl;
        return;
    }
    if (q.front == -1)
        q.front = 0;
    q.rear = (q.rear + 1) % qn;
    q.arr[q.rear] = val;
}

int dequeue(Queue& q) {
    if (isQueueEmpty(q)) {
        cout << "queue is empty" << endl;
        return -1;
    }
    int val = q.arr[q.front];
    if (q.front == q.rear) {
        q.front = -1;
        q.rear = -1;
    }
    else {
        q.front = (q.front + 1) % qn;
    }
    return val;
}

int peek(Queue& q) {
    if (isQueueEmpty(q))
        return -1;
    return q.arr[q.front];
}

bool inQueue(Queue& q, int val) {
    int i = q.front;
    for (int k = 0; k < queueSize(q); k++) {
        if (q.arr[i] == val)
            return true;
        i = (i + 1) % qn;
    }
    return false;
}
bool removeFromQueue(Queue& q, int val) {
    bool found = false;
    int n = queueSize(q);
    for (int k = 0; k < n; k++) {
        int x = dequeue(q);
        if (x == val)
            found = true;
        else
            enqueue(q, x);
    }
    return found;
}

void displayQueue(Queue& q) {
    if (isQueueEmpty(q)) {
        cout << "the waiting list is empty" << endl;
        return;
    }
    int i = q.front;
    for (int k = 0; k < queueSize(q); k++) {
        cout << k + 1 << "learner id : " << q.arr[i] << endl;
        i = (i + 1) % qn;
    }
}