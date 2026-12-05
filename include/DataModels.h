
#pragma once
#include <string>
using namespace std;

struct Learner {
    int id;
    string name;
    int age;
    string phone;
};

struct LanguageClass {
    int classID;
    string language;
    string level;
    string instructor;
    int capacity;
    int enrolledCount;
};

struct Action {
    int learnerID;
    string actionType;
    int oldClassID;   
    int newClassID;  
};

struct Enrollment {
    int learnerID;
    int classID;
};