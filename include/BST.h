#pragma once
#include "DataModels.h"

class LearnerBST {
private:
    struct Node {
        Learner data;
        Node* left;
        Node* right;
    };
    Node* root;
    int count;
    Node* insertNode(Node* node, Learner learner);
    Node* searchNode(Node* node, int id);
    Node* removeNode(Node* node, int id);
    Node* findMin(Node* node);              
    void inorder(Node* node);
    void preorder(Node* node);
    void fillArray(Node* node, Learner arr[], int& index);
    void destroyTree(Node* node);

public:
    LearnerBST();
    ~LearnerBST();
    bool insert(Learner learner);           
    Learner* search(int id);                
    bool update(int id, string name, int age, string phone);  
    bool remove(int id);                    
    void displayInorder();                 
    void displayPreorder();
    void copyToArray(Learner arr[]);        
    bool isEmpty();
    int size();
};