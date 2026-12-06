#pragma once
#pragma once
#include "DataModels.h"
#include "queue.h"

class ClassList {
private:
    struct Node {
        LanguageClass data;
        WaitingQueue waitingList;
        Node* next;
    };
    Node* head;
    int count;
public:
    ClassList();
    ~ClassList();

    bool insert(LanguageClass newClass);     
    bool remove(int classID);                
    LanguageClass* search(int classID);     
    bool update(int classID, string language, string level,
    string instructor, int capacity);  
    WaitingQueue* getWaitingList(int classID);     
    void removeFromAllWaitingLists(int learnerID); 
    void display();                          
    bool isEmpty();
    int size();
};
class EnrollmentList {
private:
    struct Node {
        Enrollment data;
        Node* next;
    };
    Node* head;
    int count;

public:
    EnrollmentList();
    ~EnrollmentList();
    bool insert(int learnerID, int classID); 
    bool remove(int learnerID, int classID); 
    bool search(int learnerID, int classID);
    bool hasLearner(int learnerID);
    bool hasClass(int classID);
    void display();
    bool isEmpty();
    int size();
};