#ifndef FILES_H
#define FILES_H

#include "models.h"


void saveDoctors(Doctor doctors[], int doctorCount);
void savePatients(Patient patients[], int patientCount);
void saveAppointments(Appointment appointments[], int appointmentCount);


void loadDoctors(Doctor doctors[], int *doctorCount);
void loadPatients(Patient patients[], int *patientCount);
void loadAppointments(Appointment appointments[], int *appointmentCount);

#endif