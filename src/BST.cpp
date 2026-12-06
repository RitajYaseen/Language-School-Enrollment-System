#include <iostream>
#include <cstddef>
#include "bst.h"
using namespace std;

static void printLearner(Learner l) {
    cout << "id : " << l.id << " name : " << l.name
        << " age: " << l.age << " phone : " << l.phone << endl;
}

LearnerBST::LearnerBST() {
    root = NULL;
    count = 0;
}

LearnerBST::~LearnerBST() {
    destroyTree(root);
}
LearnerBST::Node* LearnerBST::insertNode(Node* node, Learner learner) {
    if (node == NULL) {
        Node* newNode = new Node;
        newNode->data = learner;
        newNode->left = NULL;
        newNode->right = NULL;
        return newNode;
    }
    if (learner.id < node->data.id)
        node->left = insertNode(node->left, learner);
    else
        node->right = insertNode(node->right, learner);
    return node;
          }
LearnerBST::Node* LearnerBST::searchNode(Node* node, int id) {
    if (node == NULL || node->data.id == id)
        return node;
    if (id < node->data.id)
        return searchNode(node->left, id);
    return searchNode(node->right, id);
}
LearnerBST::Node* LearnerBST::findMin(Node* node) {
    while (node->left != NULL)
        node = node->left;
    return node;
}
LearnerBST::Node* LearnerBST::removeNode(Node* node, int id) {
    if (node == NULL)
        return NULL;

    if (id < node->data.id) {
        node->left = removeNode(node->left, id);
    }
    else if (id > node->data.id) {
        node->right = removeNode(node->right, id);
    }
    else {
        if (node->left == NULL) {
            Node* child = node->right;
            delete node;
            return child;
        }
        if (node->right == NULL) {
            Node* child = node->left;
            delete node;
            return child;
        }
        Node* successor = findMin(node->right);
        node->data = successor->data;
        node->right = removeNode(node->right, successor->data.id);
    }
    return node;
}
void LearnerBST::inorder(Node* node) {
    if (node == NULL)
        return;
    inorder(node->left);
    printLearner(node->data);
    inorder(node->right);
}
void LearnerBST::preorder(Node* node) {
    if (node == NULL)
        return;
    printLearner(node->data);
    preorder(node->left);
    preorder(node->right);
}
void LearnerBST::fillArray(Node* node, Learner arr[], int& index) {
    if (node == NULL)
        return;
    fillArray(node->left, arr, index);
    arr[index] = node->data;
    index++;
    fillArray(node->right, arr, index);
}
void LearnerBST::destroyTree(Node* node) {
    if (node == NULL)
        return;
    destroyTree(node->left);
    destroyTree(node->right);
    delete node;
}
bool LearnerBST::insert(Learner learner) {
    if (search(learner.id) != NULL)
        return false;
    root = insertNode(root, learner);
    count++;
    return true;
}

Learner* LearnerBST::search(int id) {
    Node* node = searchNode(root, id);
    if (node == NULL)
        return NULL;
    return &node->data;
}

bool LearnerBST::update(int id, string name, int age, string phone) {
    Learner* learner = search(id);
    if (learner == NULL)
        return false;

    learner->name = name;
    learner->age = age;
    learner->phone = phone;
    return true;
}

bool LearnerBST::remove(int id) {
    if (search(id) == NULL)
        return false;

    root = removeNode(root, id);
    count--;
    return true;
}
void LearnerBST::displayInorder() {
    if (isEmpty()) {
        cout << "no learners yet " << endl;
        return;
    }
    inorder(root);
    cout << "total learners : " << count << endl;
}

void LearnerBST::displayPreorder() {
    if (isEmpty()) {
        cout << "no learners yet" << endl;
        return;
    }
    preorder(root);
    cout << "total learner : " << count << endl;
}
void LearnerBST::copyToArray(Learner arr[]) {
    int index = 0;
    fillArray(root, arr, index);
}
bool LearnerBST::isEmpty() {
    return root == NULL;
}
int LearnerBST::size() {
    return count;
}