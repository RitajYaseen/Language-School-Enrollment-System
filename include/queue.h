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

    WaitingQueue(const WaitingQueue&) = delete;
    WaitingQueue& operator=(const WaitingQueue&) = delete;

    void enqueue(int learnerID);
    bool dequeue(int& learnerID);
    bool front(int& learnerID) const;
    bool isEmpty() const;
    int size() const;
    bool contains(int learnerID) const;
    bool removeByID(int learnerID);
    void displayQueue() const;
};