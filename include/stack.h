#pragma once
#include <iostream>
#include <string>
using namespace std;

struct Action {
    int learnerID = 0;
    string actionType;      
    int oldClassID = -1;   
    int newClassID = -1;
};

Action stackArr[10];
int top = -1;
int sn = 10;

bool isStackEmpty() {
    return top == -1;
}

bool isStackFull() {
    return top == sn - 1;
}

int stackSize() {
    return top + 1;
}

void push(Action a) {
    if (isStackFull()) {
        cout << "Stack Overflow" << endl;
        return;
    }
    top++;
    stackArr[top] = a;
}

Action pop() {
    Action a;
    if (isStackEmpty()) {
        cout << "atack underflow" << endl;
        return a;
    }
    a = stackArr[top];
    top--;
    return a;
}

Action peekStack() {
    Action a;
    if (isStackEmpty()) {
        cout << "stack is empty" << endl;
        return a;
    }
    return stackArr[top];
}

void removeOldest() {
    for (int i = 0; i < top; i++)
        stackArr[i] = stackArr[i + 1];
    top--;
    cout << "history is full, the oldest action is removed" << endl;
}

void clearStack() {
    top = -1;
}