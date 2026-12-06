#include <iostream>
#include "enrollment.h"

using namespace std;

const int MAX_ENROLLMENTS = 1000;

static Enrollment enrollments[MAX_ENROLLMENTS];
static int enrollmentCount = 0;

bool isEnrolled(int learnerID, int classID) {
    for (int i = 0; i < enrollmentCount; i++) {
        if (enrollments[i].learnerID == learnerID &&
            enrollments[i].classID == classID) {
            return true;
        }
    }

    return false;
}

void displayEnrollments() {
    if (enrollmentCount == 0) {
        cout << "No enrollments found.\n";
        return;
    }

    cout << "\n--- Current Enrollments ---\n";

    for (int i = 0; i < enrollmentCount; i++) {
        cout << "Learner ID: " << enrollments[i].learnerID
            << " | Class ID: " << enrollments[i].classID
            << endl;
    }
}

static int findEnrollment(int learnerID, int classID) {
    for (int i = 0; i < enrollmentCount; i++) {
        if (enrollments[i].learnerID == learnerID &&
            enrollments[i].classID == classID) {
            return i;
        }
    }

    return -1;
}

static bool addEnrollmentRecord(int learnerID, int classID) {
    if (enrollmentCount >= MAX_ENROLLMENTS) {
        return false;
    }

    if (isEnrolled(learnerID, classID)) {
        return false;
    }

    enrollments[enrollmentCount].learnerID = learnerID;
    enrollments[enrollmentCount].classID = classID;

    enrollmentCount++;

    return true;
}

static bool removeEnrollmentRecord(int learnerID, int classID) {
    int index = findEnrollment(learnerID, classID);

    if (index == -1) {
        return false;
    }

    for (int i = index; i < enrollmentCount - 1; i++) {
        enrollments[i] = enrollments[i + 1];
    }

    enrollmentCount--;

    return true;
}
void testEnrollment() {
    cout << "\n--- Enrollment Testing ---\n";

    cout << "Test 1 - Add enrollment: "
        << addEnrollmentRecord(101, 5) << endl;

    cout << "Test 2 - Add another enrollment: "
        << addEnrollmentRecord(102, 3) << endl;

    cout << "Test 3 - Duplicate enrollment: "
        << addEnrollmentRecord(101, 5) << endl;

    cout << "Test 4 - Search existing enrollment: "
        << isEnrolled(101, 5) << endl;

    cout << "Test 5 - Search missing enrollment: "
        << isEnrolled(999, 5) << endl;

    displayEnrollments();

    cout << "Test 6 - Remove enrollment: "
        << removeEnrollmentRecord(101, 5) << endl;

    cout << "Test 7 - Remove missing enrollment: "
        << removeEnrollmentRecord(999, 5) << endl;

    displayEnrollments();
}

static int countLearnerEnrollments(int learnerID) {
    int count = 0;

    for (int i = 0; i < enrollmentCount; i++) {
        if (enrollments[i].learnerID == learnerID) {
            count++;
        }
    }

    return count;
}
bool hasActiveEnrollments(int learnerID) {
    return countLearnerEnrollments(learnerID) > 0;
}

bool hasClassEnrollments(int classID) {
    for (int i = 0; i < enrollmentCount; i++) {
        if (enrollments[i].classID == classID) {
            return true;
        }
    }

    return false;
}

static int countClassEnrollments(int classID) {
    int count = 0;

    for (int i = 0; i < enrollmentCount; i++) {
        if (enrollments[i].classID == classID) {
            count++;
        }
    }

    return count;
}
        