#include "search.h"


int linearSearchPatient(Patient patients[], int patientCount, int patientID)
{
    for (int i = 0; i < patientCount; i++)
    {
        if (patients[i].id == patientID)
            return i;
    }
    return -1;
}


int linearSearchDoctor(Doctor doctors[], int doctorCount, int doctorID)
{
    for (int i = 0; i < doctorCount; i++)
    {
        if (doctors[i].id == doctorID)
            return i;
    }
    return -1;
}


int linearSearchAppointment(Appointment appointments[], int appointmentCount, int appointmentID)
{
    for (int i = 0; i < appointmentCount; i++)
    {
        if (appointments[i].appointmentID == appointmentID)
            return i;
    }
    return -1;
}


int binarySearchPatient(Patient patients[], int patientCount, int patientID)
{
    int low = 0;
    int high = patientCount - 1;

    while (low <= high)
    {
        int mid = (low + high) / 2;

        if (patients[mid].id == patientID)
            return mid;
        else if (patients[mid].id < patientID)
            low = mid + 1;
        else
            high = mid - 1;
    }

    return -1;
}


int binarySearchDoctor(Doctor doctors[], int doctorCount, int doctorID)
{
    int low = 0;
    int high = doctorCount - 1;

    while (low <= high)
    {
        int mid = (low + high) / 2;

        if (doctors[mid].id == doctorID)
            return mid;
        else if (doctors[mid].id < doctorID)
            low = mid + 1;
        else
            high = mid - 1;
    }

    return -1;
}


int binarySearchAppointment(Appointment appointments[], int appointmentCount, int appointmentID)
{
    int low = 0;
    int high = appointmentCount - 1;

    while (low <= high)
    {
        int mid = (low + high) / 2;

        if (appointments[mid].appointmentID == appointmentID)
            return mid;
        else if (appointments[mid].appointmentID < appointmentID)
            low = mid + 1;
        else
            high = mid - 1;
    }

    return -1;
}