#pragma once

class WaitingQueue {
private:
    struct Node {
        int learnerID;
        Node* next;
    };

    Node* frontNode;
    Node* rearNode;
    int count;

public:
    WaitingQueue();
    ~WaitingQueue();

    void enqueue(int learnerID);
    bool dequeue(int& learnerID);   
    bool front(int& learnerID);     
    bool isEmpty();
    int size();
    bool contains(int learnerID);   
    bool removeByID(int learnerID); 
    void displayQueue();
};