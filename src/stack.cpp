#include <cstddef>
#include "stack.h"

ActionStack::ActionStack(){
    topNode = NULL;
    count = 0;
}

ActionStack::~ActionStack(){
    Action temp;
    while (pop(temp)) {
    }
}

void ActionStack::push(Action action){
    Node* newNode = new Node;
    newNode->data = action;
    newNode->next = topNode;
    topNode = newNode;
    count++;
}

bool ActionStack::pop(Action& action){
    if (isEmpty())
        return false;

    Node* temp = topNode;
    action = temp->data;
    topNode = topNode->next;
    delete temp;
    count--;
    return true;
}

bool ActionStack::top(Action& action){
    if (isEmpty())
        return false;

    action = topNode->data;
    return true;
}

bool ActionStack::isEmpty(){
    return topNode == NULL;
}

int ActionStack::size(){
    return count;
}