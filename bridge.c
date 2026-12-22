
#include <stdio.h>
#include <string.h>

#include "models.h"
#include "files.h"

#define MAX_RECORDS 100

#define EXPORT __declspec(dllexport)

static Doctor doctors[MAX_RECORDS];
static Patient patients[MAX_RECORDS];
static Appointment appointments[MAX_RECORDS];

static int doctorCount = 0;
static int patientCount = 0;
static int appointmentCount = 0;
static int initialized = 0;

static void recalculateBookedPatients()
{
    for (int i = 0; i < doctorCount; i++)
        doctors[i].bookedPatients = 0;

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
}

EXPORT void hms_init()
{
    if (initialized)
        return;

    loadDoctors(doctors, &doctorCount);
    loadPatients(patients, &patientCount);
    loadAppointments(appointments, &appointmentCount);

    recalculateBookedPatients();

    initialized = 1;
}

EXPORT int hms_get_doctor_count()
{
    hms_init();
    return doctorCount;
}

EXPORT int hms_get_doctor(
    int index,
    int *id,
    char *name,
    int nameSize,
    char *speciality,
    int specialitySize,
    int *quota,
    int *booked
)
{
    hms_init();

    if (index < 0 || index >= doctorCount)
        return 0;

    *id = doctors[index].id;

    snprintf(name, nameSize, "%s", doctors[index].name);
    snprintf(speciality, specialitySize, "%s", doctors[index].speciality);

    *quota = doctors[index].dailyQuota;
    *booked = doctors[index].bookedPatients;

    return 1;
}

EXPORT int hms_add_doctor(
    int id,
    const char *name,
    const char *speciality,
    int quota
)
{
    hms_init();

    if (doctorCount >= MAX_RECORDS)
        return 0;

    if (id <= 0 || name == NULL || speciality == NULL ||
        name[0] == '\0' || speciality[0] == '\0' || quota <= 0)
        return -2;

    for (int i = 0; i < doctorCount; i++)
        if (doctors[i].id == id)
            return -1;

    doctors[doctorCount].id = id;

    snprintf(doctors[doctorCount].name,
             sizeof(doctors[doctorCount].name), "%s", name);

    snprintf(doctors[doctorCount].speciality,
             sizeof(doctors[doctorCount].speciality), "%s", speciality);

    doctors[doctorCount].dailyQuota = quota;
    doctors[doctorCount].bookedPatients = 0;

    doctorCount++;
    saveDoctors(doctors, doctorCount);

    return 1;
}

EXPORT int hms_get_patient_count()
{
    hms_init();
    return patientCount;
}

EXPORT int hms_get_patient(
    int index,
    int *id,
    char *name,
    int nameSize,
    int *age,
    int *gender
)
{
    hms_init();

    if (index < 0 || index >= patientCount)
        return 0;

    *id = patients[index].id;

    snprintf(name, nameSize, "%s", patients[index].name);

    *age = patients[index].age;
    *gender = (int)patients[index].gender;

    return 1;
}

EXPORT int hms_add_patient(
    int id,
    const char *name,
    int age,
    int gender
)
{
    hms_init();

    if (patientCount >= MAX_RECORDS)
        return 0;

    if (id <= 0 || name == NULL || name[0] == '\0' ||
        age <= 0 || (gender != 0 && gender != 1))
        return -2;

    for (int i = 0; i < patientCount; i++)
        if (patients[i].id == id)
            return -1;

    patients[patientCount].id = id;

    snprintf(patients[patientCount].name,
             sizeof(patients[patientCount].name), "%s", name);

    patients[patientCount].age = age;
    patients[patientCount].gender = (Gender)gender;

    patientCount++;
    savePatients(patients, patientCount);

    return 1;
}

EXPORT int hms_get_appointment_count()
{
    hms_init();
    return appointmentCount;
}

EXPORT int hms_get_appointment(
    int index,
    int *appointmentID,
    int *patientID,
    int *doctorID,
    char *report,
    int reportSize,
    int *isActive,
    int *isCompleted
)
{
    hms_init();

    if (index < 0 || index >= appointmentCount)
        return 0;

    *appointmentID = appointments[index].appointmentID;
    *patientID = appointments[index].patientID;
    *doctorID = appointments[index].doctorID;

    snprintf(report, reportSize, "%s", appointments[index].report);

    *isActive = appointments[index].isActive;
    *isCompleted = appointments[index].isCompleted;

    return 1;
}

EXPORT int hms_book_appointment(int patientID, int doctorID)
{
    hms_init();

    if (appointmentCount >= MAX_RECORDS)
        return 0;

    int patientFound = 0;
    int doctorIndex = -1;

    for (int i = 0; i < patientCount; i++)
        if (patients[i].id == patientID)
            patientFound = 1;

    for (int i = 0; i < doctorCount; i++)
        if (doctors[i].id == doctorID)
            doctorIndex = i;

    if (!patientFound || doctorIndex == -1)
        return -1;

    if (doctors[doctorIndex].bookedPatients >=
        doctors[doctorIndex].dailyQuota)
        return -2;

    int newID = 1;

    for (int i = 0; i < appointmentCount; i++)
        if (appointments[i].appointmentID >= newID)
            newID = appointments[i].appointmentID + 1;

    Appointment *a = &appointments[appointmentCount];

    a->appointmentID = newID;
    a->patientID = patientID;
    a->doctorID = doctorID;
    a->report[0] = '\0';
    a->isActive = 1;
    a->isCompleted = 0;

    appointmentCount++;
    doctors[doctorIndex].bookedPatients++;

    saveAppointments(appointments, appointmentCount);
    saveDoctors(doctors, doctorCount);

    return newID;
}

EXPORT int hms_cancel_appointment(int appointmentID)
{
    hms_init();

    for (int i = 0; i < appointmentCount; i++)
    {
        if (appointments[i].appointmentID == appointmentID)
        {
            if (appointments[i].isActive == 0)
                return -1;

            appointments[i].isActive = 0;

            recalculateBookedPatients();

            saveAppointments(appointments, appointmentCount);
            saveDoctors(doctors, doctorCount);

            return 1;
        }
    }

    return 0;
}

EXPORT int hms_add_report(int appointmentID, const char *report)
{
    hms_init();

    if (report == NULL || report[0] == '\0')
        return -2;

    for (int i = 0; i < appointmentCount; i++)
    {
        if (appointments[i].appointmentID == appointmentID)
        {
            if (appointments[i].isActive == 0)
                return -1;

            snprintf(appointments[i].report,
                     sizeof(appointments[i].report), "%s", report);

            appointments[i].isCompleted = 1;

            saveAppointments(appointments, appointmentCount);

            return 1;
        }
    }

    return 0;
}

EXPORT void hms_save()
{
    hms_init();

    saveDoctors(doctors, doctorCount);
    savePatients(patients, patientCount);
    saveAppointments(appointments, appointmentCount);
}
