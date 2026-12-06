#pragma once
#include "DataModels.h"


bool enrollLearner(int learnerID, int classID); 

bool cancelEnrollment(int learnerID, int classID);   

bool transferLearner(int learnerID, int oldClassID, int newClassID);

bool processWaitingList(int classID);               

bool undoLastAction();                              

bool isEnrolled(int learnerID, int classID);

void viewWaitingList(int classID);

void displayEnrollments();

bool hasActiveEnrollments(int learnerID);      

bool hasClassEnrollments(int classID);              