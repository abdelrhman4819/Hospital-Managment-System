#include <stdio.h>
#include <string.h>
#include "doctors.h"

void addDoctor(Doctor doctors[], int *doctorCount)
{
    if (*doctorCount >= 100)
    {
        printf("Doctor list is full!\n");
        return;
    }

    int newID;
    int isDuplicate;

    printf("Enter Doctor ID: ");
    scanf("%d", &newID);

    do
    {
        isDuplicate = 0;

        for (int i = 0; i < *doctorCount; i++)
        {
            if (doctors[i].id == newID)
            {
                isDuplicate = 1;
                printf("This ID already exists! Enter another ID: ");
                scanf("%d", &newID);
                break;
            }
        }

    } while (isDuplicate == 1);

    doctors[*doctorCount].id = newID;

    getchar();

    printf("Enter Doctor Name: ");
    fgets(doctors[*doctorCount].name, 100, stdin);
    doctors[*doctorCount].name[
        strcspn(doctors[*doctorCount].name, "\n")] = '\0';

    printf("Enter Doctor Speciality: ");
    fgets(doctors[*doctorCount].speciality, 50, stdin);
    doctors[*doctorCount].speciality[
        strcspn(doctors[*doctorCount].speciality, "\n")] = '\0';

    printf("Enter Daily Quota: ");
    scanf("%d", &doctors[*doctorCount].dailyQuota);

    while (doctors[*doctorCount].dailyQuota <= 0)
    {
        printf("Invalid quota! Enter a positive number: ");
        scanf("%d", &doctors[*doctorCount].dailyQuota);
    }

    doctors[*doctorCount].bookedPatients = 0;

    (*doctorCount)++;

    printf("Doctor added successfully!\n");
}

void displayDoctors(Doctor doctors[], int doctorCount)
{
    if (doctorCount == 0)
    {
        printf("No doctors registered!\n");
        return;
    }

    for (int i = 0; i < doctorCount; i++)
    {
        printf("\nDoctor ID: %d\n", doctors[i].id);
        printf("Doctor Name: %s\n", doctors[i].name);
        printf("Doctor Speciality: %s\n", doctors[i].speciality);
        printf("Daily Quota: %d\n", doctors[i].dailyQuota);
        printf("Booked Patients: %d\n", doctors[i].bookedPatients);
    }
}

void searchDoctorsBySpeciality(Doctor doctors[], int doctorCount)
{
    char speciality[50];
    int isFound = 0;

    if (doctorCount == 0)
    {
        printf("No doctors registered!\n");
        return;
    }

    getchar();

    printf("Enter Speciality: ");
    fgets(speciality, 50, stdin);

    speciality[strcspn(speciality, "\n")] = '\0';

    for (int i = 0; i < doctorCount; i++)
    {
        if (strcmp(doctors[i].speciality, speciality) == 0)
        {
            isFound = 1;

            printf("\nDoctor ID: %d\n", doctors[i].id);
            printf("Doctor Name: %s\n", doctors[i].name);
            printf("Speciality: %s\n", doctors[i].speciality);

            if (doctors[i].bookedPatients < doctors[i].dailyQuota)
                printf("Status: Available\n");
            else
                printf("Status: Fully Booked\n");
        }
    }

    if (isFound == 0)
    {
        printf("No doctors found with this speciality!\n");
    }
}