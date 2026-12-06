#pragma once
#include "DataModels.h"

class ActionStack {
private:
    struct Node {
        Action data;
        Node* next;
    };

    Node* topNode;
    int count;

public:
    ActionStack();
    ~ActionStack();

    void push(Action action);
    bool pop(Action& action);   
    bool top(Action& action);   
    bool isEmpty();
    int size();
};