#ifndef PATIENTS_H
#define PATIENTS_H

#include "models.h"

void addPatient(Patient patients[], int *patientCount);

void displayPatients(
    Patient patients[],
    int patientCount
);

#endif