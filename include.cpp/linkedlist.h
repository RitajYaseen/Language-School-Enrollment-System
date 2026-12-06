#pragma once
#include "DataModels.h"

class ClassLinkedList {
private:
    struct Node {
        LanguageClass data;
        Node* next;
    };

    Node* head;
    int count;

public:
    ClassLinkedList();
    ~ClassLinkedList();

    ClassLinkedList(const ClassLinkedList&) = delete;
    ClassLinkedList& operator=(const ClassLinkedList&) = delete;

    bool insertClass(const LanguageClass& newClass);
    bool deleteClass(int classID);
    LanguageClass* searchClass(int classID);
    bool updateClass(const LanguageClass& updatedClass);
    void displayClasses() const;
    int countClasses() const;
    bool isEmpty() const;
};