#ifndef SEARCH_H
#define SEARCH_H

#include "models.h"


int linearSearchPatient(Patient patients[], int patientCount, int patientID);

int linearSearchDoctor(Doctor doctors[], int doctorCount, int doctorID);

int linearSearchAppointment(Appointment appointments[], int appointmentCount, int appointmentID);


int binarySearchPatient(Patient patients[], int patientCount, int patientID);

int binarySearchDoctor(Doctor doctors[], int doctorCount, int doctorID);

int binarySearchAppointment(Appointment appointments[], int appointmentCount, int appointmentID);

#endif