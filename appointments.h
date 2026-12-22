#ifndef APPOINTMENTS_H
#define APPOINTMENTS_H

#include "models.h"

void bookAppointment(
    Appointment appointments[],
    int *appointmentCount,
    Patient patients[],
    int patientCount,
    Doctor doctors[],
    int doctorCount
);

void cancelAppointment(
    Appointment appointments[],
    int appointmentCount,
    Doctor doctors[],
    int doctorCount
);

void displayAppointments(
    Appointment appointments[],
    int appointmentCount
);

void addDoctorReport(
    Appointment appointments[],
    int appointmentCount
);

void displayPatientHistory(
    Appointment appointments[],
    int appointmentCount
);

void displayDoctorHistory(
    Appointment appointments[],
    int appointmentCount
);

#endif