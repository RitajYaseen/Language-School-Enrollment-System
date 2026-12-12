#pragma once 
#include <iostream>
#include <string>
using namespace std;


struct Node {
    int id = 0;
    string name;
    int age = 0;
    string phone;
    Node* left = nullptr;
    Node* right = nullptr;
    
    
};

Node* root = nullptr;
int learnerCount = 0;
int maxLearners = 100;

Node* createNode(int id, string name, int age, string phone) {
    Node* newNode = new Node;
    newNode->id = id;
    newNode->name = name;
    newNode->age = age;
    newNode->phone = phone;
    newNode->left = nullptr;
    newNode->right = nullptr;
    return newNode;
    
}

Node* insertLearner(Node* r, int id, string name, int age, string phone) {
    if (r == nullptr)
        return createNode(id, name, age, phone);
    if (id < r->id)
        r->left = insertLearner(r->left, id, name, age, phone);
    else if (id > r->id)
        r->right = insertLearner(r->right, id, name, age, phone);
    return r;
}

Node* searchLearner(Node* r, int id) {
    if (r == nullptr || r->id == id)
        return r;
    if (id < r->id)
        return searchLearner(r->left, id);
    return searchLearner(r->right, id);
}

Node* findMin(Node* r) {
    while (r->left != nullptr)
        r = r->left;
    return r;
}

Node* deleteLearner(Node* r, int id) {
    if (r == nullptr)
        return r;
    if (id < r->id)
        r->left = deleteLearner(r->left, id);
    else if (id > r->id)
        r->right = deleteLearner(r->right, id);
    else {
        if (r->left == nullptr) {
            Node* temp = r->right;
            delete r;
            return temp;

        }
        if (r->right == nullptr) {
            Node* temp = r->left;
            delete r;
            return temp;
        }
        Node* temp = findMin(r->right);
        r->id = temp->id;
        r->name = temp->name;
        r->age = temp->age;
        r->phone = temp->phone;
        r->right = deleteLearner(r->right, temp->id);
    }
    return r;
}

void printLearner(Node* p) {
    cout << "id  : " << p->id << " | name: " << p->name
        << " | age: " << p->age << " | phone : " << p->phone << endl;
}

void inorder(Node* r) {
    if (r == nullptr)
        return;
    inorder(r->left);
    printLearner(r);
    inorder(r->right);
}

void preorder(Node* r) {
    if (r == nullptr)
        return;
    printLearner(r);
    preorder(r->left);
    preorder(r->right);
}

void deleteTree(Node* r) {
    if (r == nullptr)
        return;
    deleteTree(r->left);
    deleteTree(r->right);
    delete r;
}