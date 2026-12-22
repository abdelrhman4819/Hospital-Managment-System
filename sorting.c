#include "sorting.h"


void bubbleSortDoctors(Doctor doctors[], int doctorCount)
{
    for (int i = 0; i < doctorCount - 1; i++)
    {
        for (int j = 0; j < doctorCount - i - 1; j++)
        {
            if (doctors[j].id > doctors[j + 1].id)
            {
                Doctor temp = doctors[j];
                doctors[j] = doctors[j + 1];
                doctors[j + 1] = temp;
            }
        }
    }
}


void bubbleSortPatients(Patient patients[], int patientCount)
{
    for (int i = 0; i < patientCount - 1; i++)
    {
        for (int j = 0; j < patientCount - i - 1; j++)
        {
            if (patients[j].id > patients[j + 1].id)
            {
                Patient temp = patients[j];
                patients[j] = patients[j + 1];
                patients[j + 1] = temp;
            }
        }
    }
}


void bubbleSortAppointments(Appointment appointments[], int appointmentCount)
{
    for (int i = 0; i < appointmentCount - 1; i++)
    {
        for (int j = 0; j < appointmentCount - i - 1; j++)
        {
            if (appointments[j].appointmentID > appointments[j + 1].appointmentID)
            {
                Appointment temp = appointments[j];
                appointments[j] = appointments[j + 1];
                appointments[j + 1] = temp;
            }
        }
    }
}