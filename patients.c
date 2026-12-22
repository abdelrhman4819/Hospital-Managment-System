#include <stdio.h>
#include <string.h>
#include "patients.h"

void addPatient(Patient patients[], int *patientCount)
{
    if (*patientCount >= 100)
    {
        printf("Patient list is full!\n");
        return;
    }

    int newID;
    int isDuplicate;

    printf("Enter Patient ID: ");
    scanf("%d", &newID);

    do
    {
        isDuplicate = 0;

        for (int i = 0; i < *patientCount; i++)
        {
            if (patients[i].id == newID)
            {
                isDuplicate = 1;
                printf("This ID already exists! Enter another ID: ");
                scanf("%d", &newID);
                break;
            }
        }

    } while (isDuplicate == 1);

    patients[*patientCount].id = newID;

    getchar();

    printf("Enter Patient Name: ");
    fgets(patients[*patientCount].name, 100, stdin);

    patients[*patientCount].name[
        strcspn(patients[*patientCount].name, "\n")] = '\0';

    printf("Enter Patient Age: ");
    scanf("%d", &patients[*patientCount].age);

    while (patients[*patientCount].age <= 0)
    {
        printf("Invalid age! Enter a positive age: ");
        scanf("%d", &patients[*patientCount].age);
    }

    int genderChoice;

    printf("Enter Patient Gender (1 for Male, 2 for Female): ");
    scanf("%d", &genderChoice);

    while (genderChoice != 1 && genderChoice != 2)
    {
        printf("Invalid choice! Enter 1 for Male or 2 for Female: ");
        scanf("%d", &genderChoice);
    }

    if (genderChoice == 1)
        patients[*patientCount].gender = MALE;
    else
        patients[*patientCount].gender = FEMALE;

    (*patientCount)++;

    printf("Patient added successfully!\n");
}

void displayPatients(Patient patients[], int patientCount)
{
    if (patientCount == 0)
    {
        printf("No patients registered!\n");
        return;
    }

    for (int i = 0; i < patientCount; i++)
    {
        printf("\nPatient ID: %d\n", patients[i].id);
        printf("Patient Name: %s\n", patients[i].name);
        printf("Patient Age: %d\n", patients[i].age);

        if (patients[i].gender == MALE)
            printf("Patient Gender: Male\n");
        else
            printf("Patient Gender: Female\n");
    }
}