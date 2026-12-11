#pragma once
#include <iostream>
#include <string>
using namespace std;
#include "bst.h"

Node* arr[100];
int arrSize = 0;

void copyTree(Node* r) {
    if (r == nullptr)
        return;
    copyTree(r->left);
    arr[arrSize] = r;
    arrSize++;
    copyTree(r->right);
}

void bubbleSort() {
    for (int i = 0; i < arrSize - 1; i++) {
        for (int j = 0; j < arrSize - i - 1; j++) {
            if (arr[j]->name > arr[j + 1]->name) {
                Node* temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void displaySortedByName() {
    if (root == nullptr) {
        cout << "no learners yet" << endl;
        return;
    }
    arrSize = 0;
    copyTree(root);
    bubbleSort();
    for (int i = 0; i < arrSize; i++)
        cout << arr[i]->name << " | id : " << arr[i]->id << " | age: " << arr[i]->age
        << " | phone: " << arr[i]->phone << endl;
}