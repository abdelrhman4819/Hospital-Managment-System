#include <stdio.h>
#include <string.h>
#include "appointments.h"

// Book Appointment
void bookAppointment(
    Appointment appointments[],
    int *appointmentCount,
    Patient patients[],
    int patientCount,
    Doctor doctors[],
    int doctorCount)
{
    int patientID;
    int doctorID;
    int patientFound = 0;
    int doctorFound = 0;
    char speciality[50];

    if (*appointmentCount >= 100)
    {
        printf("Appointment list is full!\n");
        return;
    }

    if (patientCount == 0 || doctorCount == 0)
    {
        printf("No patients or doctors registered!\n");
        return;
    }

    // Find Patient
    printf("Enter Patient ID: ");
    scanf("%d", &patientID);

    for (int i = 0; i < patientCount; i++)
    {
        if (patients[i].id == patientID)
        {
            patientFound = 1;
            break;
        }
    }

    if (patientFound == 0)
    {
        printf("Patient not found!\n");
        return;
    }

    // Enter Speciality
    getchar();

    printf("Enter Doctor Speciality: ");
    fgets(speciality, 50, stdin);
    speciality[strcspn(speciality, "\n")] = '\0';

    // Display Available Doctors
    printf("\nAvailable Doctors:\n");

    for (int i = 0; i < doctorCount; i++)
    {
        if (strcmp(doctors[i].speciality, speciality) == 0 &&
            doctors[i].bookedPatients < doctors[i].dailyQuota)
        {
            printf("Doctor ID: %d\n", doctors[i].id);
            printf("Doctor Name: %s\n", doctors[i].name);
            printf("Available Sessions: %d\n",
                   doctors[i].dailyQuota - doctors[i].bookedPatients);
            doctorFound = 1;
        }
    }

    if (doctorFound == 0)
    {
        printf("No available doctors in this speciality!\n");
        return;
    }

    // Choose Doctor
    printf("\nEnter Doctor ID: ");
    scanf("%d", &doctorID);

    doctorFound = 0;

    for (int i = 0; i < doctorCount; i++)
    {
        if (doctors[i].id == doctorID &&
            strcmp(doctors[i].speciality, speciality) == 0)
        {
            doctorFound = 1;

            if (doctors[i].bookedPatients >= doctors[i].dailyQuota)
            {
                printf("Doctor has no available sessions!\n");
                return;
            }

            appointments[*appointmentCount].appointmentID =
                *appointmentCount + 1;

            appointments[*appointmentCount].patientID = patientID;
            appointments[*appointmentCount].doctorID = doctorID;
            appointments[*appointmentCount].isActive = 1;
            appointments[*appointmentCount].isCompleted = 0;
            appointments[*appointmentCount].report[0] = '\0';

            doctors[i].bookedPatients++;

            (*appointmentCount)++;

            printf("Appointment booked successfully!\n");
            return;
        }
    }

    if (doctorFound == 0)
    {
        printf("Invalid Doctor ID or doctor does not match the speciality!\n");
    }
}

// Cancel Appointment
void cancelAppointment(
    Appointment appointments[],
    int appointmentCount,
    Doctor doctors[],
    int doctorCount)
{
    int appointmentID;

    printf("Enter Appointment ID to cancel: ");
    scanf("%d", &appointmentID);

    for (int i = 0; i < appointmentCount; i++)
    {
        if (appointments[i].appointmentID == appointmentID)
        {
            if (appointments[i].isActive == 0)
            {
                printf("This appointment is already cancelled!\n");
                return;
            }

            appointments[i].isActive = 0;

            for (int j = 0; j < doctorCount; j++)
            {
                if (appointments[i].doctorID == doctors[j].id)
                {
                    if (doctors[j].bookedPatients > 0)
                        doctors[j].bookedPatients--;

                    break;
                }
            }

            printf("Appointment cancelled successfully!\n");
            return;
        }
    }

    printf("Appointment not found!\n");
}

// Display Appointments
void displayAppointments(
    Appointment appointments[],
    int appointmentCount)
{
    if (appointmentCount == 0)
    {
        printf("No appointments found!\n");
        return;
    }

    for (int i = 0; i < appointmentCount; i++)
    {
        printf("\nAppointment ID: %d\n",
               appointments[i].appointmentID);

        printf("Patient ID: %d\n", appointments[i].patientID);
        printf("Doctor ID: %d\n", appointments[i].doctorID);

        if (appointments[i].isActive == 1)
            printf("Status: Active\n");
        else
            printf("Status: Cancelled\n");

        if (appointments[i].isCompleted == 1)
            printf("Doctor Report: %s\n", appointments[i].report);
        else
            printf("Report not available yet\n");
    }
}

// Add Doctor Report
void addDoctorReport(
    Appointment appointments[],
    int appointmentCount)
{
    int appointmentID;

    printf("Enter Appointment ID: ");
    scanf("%d", &appointmentID);
    getchar();

    for (int i = 0; i < appointmentCount; i++)
    {
        if (appointments[i].appointmentID == appointmentID)
        {
            if (appointments[i].isActive == 0)
            {
                printf("This appointment is cancelled!\n");
                return;
            }

            if (appointments[i].isCompleted == 1)
            {
                printf("Report already added!\n");
                return;
            }

            printf("Enter Doctor Report: ");
            fgets(appointments[i].report, 200, stdin);

            appointments[i].report[
                strcspn(appointments[i].report, "\n")] = '\0';

            appointments[i].isCompleted = 1;

            printf("Doctor report added successfully!\n");
            return;
        }
    }

    printf("Appointment not found!\n");
}

// Display Patient History
void displayPatientHistory(
    Appointment appointments[],
    int appointmentCount)
{
    int patientID;
    int isFound = 0;

    printf("Enter Patient ID: ");
    scanf("%d", &patientID);

    // Appointments are displayed in ID order
    for (int i = 0; i < appointmentCount; i++)
    {
        if (appointments[i].patientID == patientID)
        {
            isFound = 1;

            printf("\nAppointment ID: %d\n",
                    appointments[i].appointmentID);

            printf("Doctor ID: %d\n", appointments[i].doctorID);

            if (appointments[i].isActive == 1)
                printf("Status: Active\n");
            else
                printf("Status: Cancelled\n");

            if (appointments[i].isCompleted == 1)
                printf("Doctor Report: %s\n", appointments[i].report);
            else
                printf("Report not available yet\n");
        }
    }

    if (isFound == 0)
        printf("No appointments found for this patient!\n");
}

// Display Doctor History
void displayDoctorHistory(
    Appointment appointments[],
    int appointmentCount)
{
    int doctorID;
    int isFound = 0;

    printf("Enter Doctor ID: ");
    scanf("%d", &doctorID);

    // Appointments are displayed in ID order
    for (int i = 0; i < appointmentCount; i++)
    {
        if (appointments[i].doctorID == doctorID)
        {
            isFound = 1;

            printf("\nAppointment ID: %d\n",
                    appointments[i].appointmentID);

            printf("Patient ID: %d\n", appointments[i].patientID);

            if (appointments[i].isActive == 1)
                printf("Status: Active\n");
            else
                printf("Status: Cancelled\n");

            if (appointments[i].isCompleted == 1)
                printf("Doctor Report: %s\n", appointments[i].report);
            else
                printf("Report not available yet\n");
        }
    }

    if (isFound == 0)
        printf("No appointments found for this doctor!\n");
}