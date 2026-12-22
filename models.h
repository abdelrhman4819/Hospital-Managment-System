#ifndef MODELS_H
#define MODELS_H

typedef struct{
    int id;
    char name[100];
    char speciality[50];
    int dailyQuota;
    int bookedPatients;
} Doctor;
typedef enum {
    MALE,FEMALE
} Gender;
typedef struct 
{
    int id;
    char name[100];
    int age;
    Gender gender ;
} Patient;

typedef struct{
    int appointmentID;
    int patientID;
    int doctorID;
    char report[200];
    int isActive ;
    int isCompleted;
} Appointment;

#endif