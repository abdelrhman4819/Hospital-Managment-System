#ifndef DOCTORS_H
#define DOCTORS_H

#include "models.h"

void addDoctor(Doctor doctors[], int *doctorCount);

void displayDoctors(
    Doctor doctors[],
    int doctorCount
);

void searchDoctorsBySpeciality(
    Doctor doctors[],
    int doctorCount
);

#endif