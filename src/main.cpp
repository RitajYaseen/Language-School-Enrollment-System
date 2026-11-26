#include "enrollment.h"
#include <iostream>
#include <limits>
using namespace std;

void displayMenu() {
    cout << "\n========================================\n";
    cout << "   LANGUAGE SCHOOL ENROLLMENT SYSTEM\n";
    cout << "========================================\n";

    cout << "1.  Add Learner\n";
    cout << "2.  Search Learner\n";
    cout << "3.  Delete Learner\n";
    cout << "4.  Display All Learners\n";
    cout << "5.  Add Language Class\n";
    cout << "6.  Search Language Class\n";
    cout << "7.  Update Language Class\n";
    cout << "8.  Delete Language Class\n";
    cout << "9.  Display All Classes\n";
    cout << "10. Enroll Learner\n";
    cout << "11. Cancel Enrollment\n";
    cout << "12. Transfer Learner\n";
    cout << "13. View Waiting List\n";
    cout << "14. View Registration History\n";
    cout << "15. Sort Learners by Name\n";
    cout << "16. Sort Learners by ID\n";
    cout << "17. Display All Enrollments\n";
    cout << "0.  Exit\n";

    cout << "========================================\n";
    cout << "Enter your choice: ";
}

int main() {
   
    int choice;

    do {
        displayMenu();

        if (!(cin >> choice)) {
            if (cin.eof())
                return 0;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter a number.\n";
            continue;
        }

        if (choice == 0) {
            cout << "Thank you for using our system!\n";
            break;
        }
        else if (choice == 17) {
            displayEnrollments();
        }
        else if (choice >= 1 && choice <= 16) {
            cout << "Feature under development.\n";
        }
        else {
            cout << "Invalid choice. Try again.\n";
        }

    } while (true);

    return 0;
}