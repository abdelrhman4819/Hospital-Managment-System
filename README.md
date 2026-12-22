# Hospital Management System

## Project Overview

The **Hospital Management System** is an application designed to help a hospital operator manage doctors, patients, appointments, and medical reports.

The project uses:

- **C** for the backend logic and data management.
- **Python 3** with **CustomTkinter** for the graphical user interface (GUI).
- **ctypes** to connect the Python GUI to the C backend through a DLL.

## Team Members

| Student   | Full Name                |
|-----------|--------------------------|
| Student 1 | Abdelrhman Ahmed Mostafa |
| Student 2 | Marwan Khalil Mohamed    |
| Student 3 | Yousef Hesham Mahmoud    |

## Main Features

- Add and display doctors, including their specialities and daily patient quotas.
- Add and display patients.
- Book an appointment for a patient with a doctor.
- Check the doctor's available quota before booking.
- Cancel an appointment and update the doctor's booked-patient count.
- Add a doctor's report to an appointment.
- Display appointment records and patient or doctor histories.
- Save records to files and load them when the application starts.

## Project Structure

```text
Hospital_Management_System/
├── main.c
├── bridge.c
├── gui.py
├── models.h
├── doctors.c
├── doctors.h
├── patients.c
├── patients.h
├── appointments.c
├── appointments.h
├── search.c
├── search.h
├── sorting.c
├── sorting.h
├── files.c
├── files.h
├── hospital.dll          # Generated after building the C backend
└── data/                 # Data files used to store records
```

## Requirements

- Windows
- Python 3
- GCC compiler (for example, through MSYS2 UCRT64)
- Python package: `customtkinter`

Install the Python dependency:

```bash
python -m pip install customtkinter
```

## Build and Run

Open a terminal in the project folder.

### 1. Build the C DLL

Using GCC, run:

```bash
gcc -shared -static-libgcc -o hospital.dll bridge.c doctors.c patients.c appointments.c search.c sorting.c files.c
```

This creates `hospital.dll`, which is loaded by the Python GUI.

### 2. Run the GUI

```bash
python gui.py
```

Make sure `hospital.dll` is in the same folder as `gui.py`.

## Programming Topics Used

| Topic         | Where It Is Used |
|---------------|------------------|
| Structs       | `models.h` defines the `Doctor`, `Patient`, and `Appointment` structures. |
| Strings       | Character arrays store names, specialities, and reports; string functions process text. |
| Files         | `files.c` contains functions for saving and loading records. |
| Linear Search | `search.c` contains linear search functions for doctors, patients, and appointments. |
| Binary Search | `search.c` contains binary search functions; records must be sorted first. |
| Bubble Sort   | `sorting.c` contains bubble sort functions for doctors, patients, and appointments. |
| Pointers      | Pointer parameters pass and update record counters, such as `int *doctorCount` and `int *patientCount`. |

**Note:** The current implementation uses pointers but does not use dynamic memory allocation with `malloc()` or `free()`. It does not currently include 2D arrays or recursion.

## Important Notes

- The C backend is accessed by the GUI through `bridge.c` and the generated `hospital.dll`.
- The application stores records in files so they can be loaded again in a later run.
- The project treats appointment timing conceptually; it does not implement a full real-time date and clock scheduling system.

## Team

Applied Programming Project — Hospital Management System
