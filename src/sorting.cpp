#include <iostream>
#include "sorting.h"
using namespace std;

void bubbleSort(Learner arr[], int n) {
    for (int step = 0; step < n - 1; step++) {
        for (int i = 0; i < n - step - 1; i++) {
            if (arr[i].name > arr[i + 1].name) {
                Learner temp = arr[i];
                arr[i] = arr[i + 1];
                arr[i + 1] = temp;
            }
        }
    }
}
void displayLearnersByName(LearnerBST& tree) {
    if (tree.isEmpty()) {
        cout << "no learners" << endl;
        return;
    }
    int n = tree.size();
    Learner* arr = new Learner[n];
    tree.copyToArray(arr);
    bubbleSort(arr, n);

    for (int i = 0; i < n; i++) {
        cout << arr[i].name << " id : " << arr[i].id
            << " age: " << arr[i].age << " Phone  :  " << arr[i].phone << endl;
    }
    delete[] arr;
}