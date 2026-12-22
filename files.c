#include <stdio.h>
#include <string.h>
#include "files.h"

// Read an integer from file
int readInteger(FILE *file, int *value)
{
    char line[50];

    if (fgets(line, sizeof(line), file) == NULL)
        return 0;

    return sscanf(line, "%d", value) == 1;
}

// Read a text line from file
int readLine(FILE *file, char text[], int size)
{
    if (fgets(text, size, file) == NULL)
        return 0;

    size_t length = strlen(text);

    if (length > 0 && text[length - 1] == '\n')
    {
        text[length - 1] = '\0';
    }
    else if (!feof(file))
    {
        int ch;

        while ((ch = fgetc(file)) != '\n' && ch != EOF)
        {
        }

        return 0;
    }

    return 1;
}

// Save Doctors
void saveDoctors(Doctor doctors[], int doctorCount)
{
    FILE *file = fopen("data/doctors.txt", "w");

    if (file == NULL)
    {
        printf("Error saving doctors!\n");
        return;
    }

    for (int i = 0; i < doctorCount; i++)
    {
        fprintf(file, "%d\n%s\n%s\n%d\n%d\n",
                doctors[i].id,
                doctors[i].name,
                doctors[i].speciality,
                doctors[i].dailyQuota,
                doctors[i].bookedPatients);
    }

    fclose(file);
}

// Save Patients
void savePatients(Patient patients[], int patientCount)
{
    FILE *file = fopen("data/patients.txt", "w");

    if (file == NULL)
    {
        printf("Error saving patients!\n");
        return;
    }

    for (int i = 0; i < patientCount; i++)
    {
        fprintf(file, "%d\n%s\n%d\n%d\n",
                patients[i].id,
                patients[i].name,
                patients[i].age,
                patients[i].gender);
    }

    fclose(file);
}

// Save Appointments
void saveAppointments(Appointment appointments[], int appointmentCount)
{
    FILE *file = fopen("data/appointments.txt", "w");

    if (file == NULL)
    {
        printf("Error saving appointments!\n");
        return;
    }

    for (int i = 0; i < appointmentCount; i++)
    {
        fprintf(file, "%d\n%d\n%d\n%s\n%d\n%d\n",
                appointments[i].appointmentID,
                appointments[i].patientID,
                appointments[i].doctorID,
                appointments[i].report,
                appointments[i].isActive,
                appointments[i].isCompleted);
    }

    fclose(file);
}

// Load Doctors
void loadDoctors(Doctor doctors[], int *doctorCount)
{
    FILE *file = fopen("data/doctors.txt", "r");

    if (file == NULL)
        return;

    while (*doctorCount < 100)
    {
        Doctor temp;

        if (!readInteger(file, &temp.id))
            break;

        if (!readLine(file, temp.name, 100))
            break;

        if (!readLine(file, temp.speciality, 50))
            break;

        if (!readInteger(file, &temp.dailyQuota))
            break;

        if (!readInteger(file, &temp.bookedPatients))
            break;

        if (temp.id <= 0 || temp.dailyQuota <= 0)
            continue;

        doctors[*doctorCount] = temp;
        (*doctorCount)++;
    }

    fclose(file);
}

// Load Patients
void loadPatients(Patient patients[], int *patientCount)
{
    FILE *file = fopen("data/patients.txt", "r");

    if (file == NULL)
        return;

    while (*patientCount < 100)
    {
        Patient temp;
        int gender;

        if (!readInteger(file, &temp.id))
            break;

        if (!readLine(file, temp.name, 100))
            break;

        if (!readInteger(file, &temp.age))
            break;

        if (!readInteger(file, &gender))
            break;

        if (temp.id <= 0 || temp.age <= 0 ||
            (gender != MALE && gender != FEMALE))
            continue;

        temp.gender = (Gender)gender;

        patients[*patientCount] = temp;
        (*patientCount)++;
    }

    fclose(file);
}

// Load Appointments
void loadAppointments(Appointment appointments[], int *appointmentCount)
{
    FILE *file = fopen("data/appointments.txt", "r");

    if (file == NULL)
        return;

    while (*appointmentCount < 100)
    {
        Appointment temp;

        if (!readInteger(file, &temp.appointmentID))
            break;

        if (!readInteger(file, &temp.patientID))
            break;

        if (!readInteger(file, &temp.doctorID))
            break;

        if (!readLine(file, temp.report, 200))
            break;

        if (!readInteger(file, &temp.isActive))
            break;

        if (!readInteger(file, &temp.isCompleted))
            break;

        if (temp.appointmentID <= 0 ||
            (temp.isActive != 0 && temp.isActive != 1) ||
            (temp.isCompleted != 0 && temp.isCompleted != 1))
            continue;

        appointments[*appointmentCount] = temp;
        (*appointmentCount)++;
    }

    fclose(file);
}