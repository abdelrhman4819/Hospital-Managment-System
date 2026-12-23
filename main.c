#include <stdio.h>

#include "doctors.h"
#include "patients.h"
#include "appointments.h"
#include "search.h"
#include "sorting.h"
#include "files.h"
#include <direct.h>   
int main()
{
    _mkdir("data");       
    Doctor doctors[100];
    int doctorCount = 0;

    Patient patients[100];
    int patientCount = 0;

    Appointment appointments[100];
    int appointmentCount = 0;

    int choice;
int subChoice;
int id;
int result;

loadDoctors(doctors, &doctorCount);
loadPatients(patients, &patientCount);
loadAppointments(appointments, &appointmentCount);

// Recalculate booked patients
for (int i = 0; i < doctorCount; i++)
{
    doctors[i].bookedPatients = 0;
}

for (int i = 0; i < appointmentCount; i++)
{
    if (appointments[i].isActive == 1)
    {
        for (int j = 0; j < doctorCount; j++)
        {
            if (appointments[i].doctorID == doctors[j].id)
            {
                doctors[j].bookedPatients++;
                break;
            }
        }
    }
}

    printf("================================\n");
    printf("   Hospital Management System\n");
    printf("================================\n");

    do
    {
        printf("\n========== MAIN MENU ==========\n");
        printf("1. Add Doctor\n");
        printf("2. Add Patient\n");
        printf("3. Display All Doctors\n");
        printf("4. Display All Patients\n");
        printf("5. Search Doctors by Speciality\n");
        printf("6. Book Appointment\n");
        printf("7. Cancel Appointment\n");
        printf("8. Add Doctor Report\n");
        printf("9. Display All Appointments\n");
        printf("10. Display Patient History\n");
        printf("11. Display Doctor History\n");
        printf("12. Linear Search\n");
        printf("13. Binary Search\n");
        printf("14. Sort Data\n");
        printf("15. Save Data\n");
        printf("0. Exit\n");
        printf("===============================\n");


        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            if (c == EOF) break;
            choice = -1;
        }


        switch (choice)
        {
        case 1:
            if (doctorCount < 100)
            {
                addDoctor(doctors, &doctorCount);
            }
            else
            {
                printf("Doctor list is full!\n");
            }
            break;

        case 2:
            if (patientCount < 100)
            {
                addPatient(patients, &patientCount);
            }
            else
            {
                printf("Patient list is full!\n");
            }
            break;

        case 3:
            printf("\nAll Doctors:\n");
            displayDoctors(doctors, doctorCount);
            break;

        case 4:
            printf("\nAll Patients:\n");
            displayPatients(patients, patientCount);
            break;

        case 5:
            searchDoctorsBySpeciality(doctors, doctorCount);
            break;

        case 6:
            if (appointmentCount < 100)
            {
                bookAppointment(
                    appointments,
                    &appointmentCount,
                    patients,
                    patientCount,
                    doctors,
                    doctorCount
                );
            }
            else
            {
                printf("Appointment list is full!\n");
            }
            break;

        case 7:
            cancelAppointment(
                appointments,
                appointmentCount,
                doctors,
                doctorCount
            );
            break;

        case 8:
            addDoctorReport(appointments, appointmentCount);
            break;

        case 9:
            displayAppointments(appointments, appointmentCount);
            break;

        case 10:
            displayPatientHistory(appointments, appointmentCount);
            break;

        case 11:
            displayDoctorHistory(appointments, appointmentCount);
            break;

        case 12:
    printf("\n1. Search Patient\n");
    printf("2. Search Doctor\n");
    printf("3. Search Appointment\n");
    printf("Enter your choice: ");
    scanf("%d", &subChoice);

    if (subChoice == 1)
    {
        printf("Enter Patient ID: ");
        scanf("%d", &id);

        result = linearSearchPatient(patients, patientCount, id);

        if (result != -1)
        {
            printf("Patient Found!\n");
            printf("Name: %s\n", patients[result].name);
            printf("Age: %d\n", patients[result].age);
        }
        else
            printf("Patient Not Found!\n");
    }
    else if (subChoice == 2)
    {
        printf("Enter Doctor ID: ");
        scanf("%d", &id);

        result = linearSearchDoctor(doctors, doctorCount, id);

        if (result != -1)
        {
            printf("Doctor Found!\n");
            printf("Name: %s\n", doctors[result].name);
            printf("Speciality: %s\n", doctors[result].speciality);
        }
        else
            printf("Doctor Not Found!\n");
    }
    else if (subChoice == 3)
    {
        printf("Enter Appointment ID: ");
        scanf("%d", &id);

        result = linearSearchAppointment(
            appointments, appointmentCount, id
        );

        if (result != -1)
        {
            printf("Appointment Found!\n");
            printf("Patient ID: %d\n", appointments[result].patientID);
            printf("Doctor ID: %d\n", appointments[result].doctorID);
        }
        else
            printf("Appointment Not Found!\n");
    }
    else
        printf("Invalid choice!\n");

    break;

        case 13:
    printf("\n1. Search Patient\n");
    printf("2. Search Doctor\n");
    printf("3. Search Appointment\n");
    printf("Enter your choice: ");
    scanf("%d", &subChoice);

    if (subChoice < 1 || subChoice > 3)
    {
        printf("Invalid choice!\n");
        break;
    }

    // Sort arrays before Binary Search
    bubbleSortDoctors(doctors, doctorCount);
    bubbleSortPatients(patients, patientCount);
    bubbleSortAppointments(appointments, appointmentCount);

    if (subChoice == 1)
    {
        printf("Enter Patient ID: ");
        scanf("%d", &id);

        result = binarySearchPatient(patients, patientCount, id);

        if (result != -1)
            printf("Patient Found: %s\n", patients[result].name);
        else
            printf("Patient Not Found!\n");
    }
    else if (subChoice == 2)
    {
        printf("Enter Doctor ID: ");
        scanf("%d", &id);

        result = binarySearchDoctor(doctors, doctorCount, id);

        if (result != -1)
            printf("Doctor Found: %s\n", doctors[result].name);
        else
            printf("Doctor Not Found!\n");
    }
    else if (subChoice == 3)
    {
        printf("Enter Appointment ID: ");
        scanf("%d", &id);

        result = binarySearchAppointment(
            appointments, appointmentCount, id
        );

        if (result != -1)
            printf("Appointment Found!\n");
        else
            printf("Appointment Not Found!\n");
    }

    break;

        case 14:
            bubbleSortDoctors(doctors, doctorCount);
            bubbleSortPatients(patients, patientCount);
            bubbleSortAppointments(appointments, appointmentCount);

            printf("All data sorted successfully by ID!\n");
            break;

        case 15:
            saveDoctors(doctors, doctorCount);
            savePatients(patients, patientCount);
            saveAppointments(appointments, appointmentCount);

            printf("Data saved successfully!\n");
            break;

        case 0:
            saveDoctors(doctors, doctorCount);
            savePatients(patients, patientCount);
            saveAppointments(appointments, appointmentCount);

            printf("Data saved. Exiting program...\n");
            break;

        default:
            printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}