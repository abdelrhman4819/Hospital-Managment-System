
import customtkinter as ctk
import ctypes
from tkinter import messagebox
import os
os.makedirs("data", exist_ok=True)
# ================= BACKEND =================

backend = ctypes.CDLL("./hospital.dll")

backend.hms_init.restype = None
backend.hms_save.restype = None

backend.hms_get_doctor_count.restype = ctypes.c_int
backend.hms_get_patient_count.restype = ctypes.c_int
backend.hms_get_appointment_count.restype = ctypes.c_int

backend.hms_get_doctor.argtypes = [
    ctypes.c_int, ctypes.POINTER(ctypes.c_int),
    ctypes.c_char_p, ctypes.c_int,
    ctypes.c_char_p, ctypes.c_int,
    ctypes.POINTER(ctypes.c_int),
    ctypes.POINTER(ctypes.c_int)
]
backend.hms_get_doctor.restype = ctypes.c_int

backend.hms_add_doctor.argtypes = [
    ctypes.c_int, ctypes.c_char_p,
    ctypes.c_char_p, ctypes.c_int
]
backend.hms_add_doctor.restype = ctypes.c_int

backend.hms_get_patient.argtypes = [
    ctypes.c_int, ctypes.POINTER(ctypes.c_int),
    ctypes.c_char_p, ctypes.c_int,
    ctypes.POINTER(ctypes.c_int),
    ctypes.POINTER(ctypes.c_int)
]
backend.hms_get_patient.restype = ctypes.c_int

backend.hms_add_patient.argtypes = [
    ctypes.c_int, ctypes.c_char_p,
    ctypes.c_int, ctypes.c_int
]
backend.hms_add_patient.restype = ctypes.c_int

backend.hms_get_appointment.argtypes = [
    ctypes.c_int,
    ctypes.POINTER(ctypes.c_int),
    ctypes.POINTER(ctypes.c_int),
    ctypes.POINTER(ctypes.c_int),
    ctypes.c_char_p, ctypes.c_int,
    ctypes.POINTER(ctypes.c_int),
    ctypes.POINTER(ctypes.c_int)
]
backend.hms_get_appointment.restype = ctypes.c_int

backend.hms_book_appointment.argtypes = [
    ctypes.c_int, ctypes.c_int
]
backend.hms_book_appointment.restype = ctypes.c_int

backend.hms_cancel_appointment.argtypes = [ctypes.c_int]
backend.hms_cancel_appointment.restype = ctypes.c_int

backend.hms_add_report.argtypes = [
    ctypes.c_int, ctypes.c_char_p
]
backend.hms_add_report.restype = ctypes.c_int

backend.hms_init()

# ================= DESIGN =================

ctk.set_appearance_mode("dark")
ctk.set_default_color_theme("blue")

BG = "#101827"
SIDEBAR = "#172338"
CARD = "#1D2D46"
BLUE = "#4DA8FF"
TEXT = "#FFFFFF"
MUTED = "#AAB7C8"


# ================= DATA FUNCTIONS =================

def get_doctors():
    result = []

    for i in range(backend.hms_get_doctor_count()):
        doctor_id = ctypes.c_int()
        quota = ctypes.c_int()
        booked = ctypes.c_int()

        name = ctypes.create_string_buffer(100)
        speciality = ctypes.create_string_buffer(50)

        ok = backend.hms_get_doctor(
            i,
            ctypes.byref(doctor_id),
            name, 100,
            speciality, 50,
            ctypes.byref(quota),
            ctypes.byref(booked)
        )

        if ok:
            result.append({
                "id": doctor_id.value,
                "name": name.value.decode("utf-8", errors="replace"),
                "speciality": speciality.value.decode("utf-8", errors="replace"),
                "quota": quota.value,
                "booked": booked.value
            })

    return result


def get_patients():
    result = []

    for i in range(backend.hms_get_patient_count()):
        patient_id = ctypes.c_int()
        age = ctypes.c_int()
        gender = ctypes.c_int()
        name = ctypes.create_string_buffer(100)

        ok = backend.hms_get_patient(
            i,
            ctypes.byref(patient_id),
            name, 100,
            ctypes.byref(age),
            ctypes.byref(gender)
        )

        if ok:
            result.append({
                "id": patient_id.value,
                "name": name.value.decode("utf-8", errors="replace"),
                "age": age.value,
                "gender": "Male" if gender.value == 0 else "Female"
            })

    return result


def get_appointments():
    result = []

    for i in range(backend.hms_get_appointment_count()):
        appointment_id = ctypes.c_int()
        patient_id = ctypes.c_int()
        doctor_id = ctypes.c_int()
        active = ctypes.c_int()
        completed = ctypes.c_int()
        report = ctypes.create_string_buffer(200)

        ok = backend.hms_get_appointment(
            i,
            ctypes.byref(appointment_id),
            ctypes.byref(patient_id),
            ctypes.byref(doctor_id),
            report, 200,
            ctypes.byref(active),
            ctypes.byref(completed)
        )

        if ok:
            result.append({
                "id": appointment_id.value,
                "patient": patient_id.value,
                "doctor": doctor_id.value,
                "report": report.value.decode("utf-8", errors="replace"),
                "active": active.value,
                "completed": completed.value
            })

    return result


# ================= MAIN APP =================

class HospitalApp(ctk.CTk):

    def __init__(self):
        super().__init__()

        self.title("MEDICARE | Hospital Management System")
        self.geometry("1250x780")
        self.minsize(1050, 650)
        self.configure(fg_color=BG)

        self.create_sidebar()

        self.main_area = ctk.CTkFrame(
            self,
            fg_color=BG,
            corner_radius=0
        )
        self.main_area.pack(side="right", fill="both", expand=True)

        self.show_page("Dashboard")

        self.protocol("WM_DELETE_WINDOW", self.exit_app)

    def exit_app(self):
        backend.hms_save()
        self.destroy()

    def create_sidebar(self):

        sidebar = ctk.CTkFrame(
            self,
            width=230,
            fg_color=SIDEBAR,
            corner_radius=0
        )
        sidebar.pack(side="left", fill="y")
        sidebar.pack_propagate(False)

        ctk.CTkLabel(
            sidebar,
            text="MEDICARE",
            font=("Arial", 26, "bold"),
            text_color=BLUE
        ).pack(pady=(35, 5))

        ctk.CTkLabel(
            sidebar,
            text="Hospital Management",
            text_color=MUTED
        ).pack(pady=(0, 35))

        for page in [
            "Dashboard",
            "Doctors",
            "Patients",
            "Appointments",
            "Reports"
        ]:
            ctk.CTkButton(
                sidebar,
                text=page,
                height=45,
                anchor="w",
                fg_color="transparent",
                hover_color="#263B59",
                command=lambda p=page: self.show_page(p)
            ).pack(fill="x", padx=15, pady=6)

        ctk.CTkButton(
            sidebar,
            text="Exit",
            fg_color="#B83240",
            hover_color="#8F2632",
            command=self.exit_app
        ).pack(side="bottom", fill="x", padx=15, pady=25)

    def clear_page(self):
        for widget in self.main_area.winfo_children():
            widget.destroy()

    def page_title(self, title):
        ctk.CTkLabel(
            self.main_area,
            text=title,
            font=("Arial", 30, "bold"),
            text_color=TEXT
        ).pack(anchor="w", padx=35, pady=(30, 15))

    def show_page(self, page):
        self.clear_page()

        if page == "Dashboard":
            self.show_dashboard()
        elif page == "Doctors":
            self.show_doctors()
        elif page == "Patients":
            self.show_patients()
        elif page == "Appointments":
            self.show_appointments()
        elif page == "Reports":
            self.show_reports()

    # ================= DASHBOARD =================

    def show_dashboard(self):
        self.page_title("Dashboard")

        doctors = get_doctors()
        patients = get_patients()
        appointments = get_appointments()

        active = sum(a["active"] == 1 for a in appointments)

        ctk.CTkLabel(
            self.main_area,
            text="Welcome to Hospital Management System",
            font=("Arial", 16),
            text_color=MUTED
        ).pack(anchor="w", padx=35, pady=10)

        cards = ctk.CTkFrame(self.main_area, fg_color="transparent")
        cards.pack(fill="x", padx=25, pady=20)

        stats = [
            ("Doctors", len(doctors), BLUE),
            ("Patients", len(patients), "#18B6C9"),
            ("Active Appointments", active, "#A855F7")
        ]

        for title, value, color in stats:
            card = ctk.CTkFrame(
                cards,
                fg_color=CARD,
                corner_radius=15
            )
            card.pack(side="left", fill="both", expand=True, padx=10)

            ctk.CTkLabel(
                card,
                text=title,
                font=("Arial", 16),
                text_color=MUTED
            ).pack(pady=(25, 5))

            ctk.CTkLabel(
                card,
                text=str(value),
                font=("Arial", 32, "bold"),
                text_color=color
            ).pack(pady=(5, 25))

        ctk.CTkLabel(
            self.main_area,
            text="Use the sidebar to manage hospital information.",
            font=("Arial", 15),
            text_color=MUTED
        ).pack(anchor="w", padx=35, pady=20)

    # ================= TABLE =================

    def create_table(self, headers, rows):

        table = ctk.CTkScrollableFrame(
            self.main_area,
            fg_color=CARD,
            corner_radius=12
        )
        table.pack(fill="both", expand=True, padx=35, pady=15)

        for col, header in enumerate(headers):
            ctk.CTkLabel(
                table,
                text=header,
                font=("Arial", 13, "bold"),
                text_color=BLUE
            ).grid(row=0, column=col, padx=12, pady=12, sticky="w")

        for row_index, row in enumerate(rows, start=1):
            for col, value in enumerate(row):
                ctk.CTkLabel(
                    table,
                    text=str(value),
                    font=("Arial", 12),
                    text_color=TEXT
                ).grid(
                    row=row_index,
                    column=col,
                    padx=12,
                    pady=10,
                    sticky="w"
                )

        return table

    # ================= DOCTORS =================

    def show_doctors(self):
        self.page_title("Doctors Management")

        ctk.CTkButton(
            self.main_area,
            text="+ Add Doctor",
            width=150,
            command=self.add_doctor_window
        ).pack(anchor="w", padx=35, pady=8)

        self.refresh_doctors()

    def refresh_doctors(self):
        doctors = get_doctors()

        rows = [
            [
                d["id"], d["name"], d["speciality"],
                d["quota"], d["booked"]
            ]
            for d in doctors
        ]

        self.create_table(
            ["ID", "Name", "Speciality", "Quota", "Booked"],
            rows
        )

    def add_doctor_window(self):

        window = ctk.CTkToplevel(self)
        window.title("Add Doctor")
        window.geometry("420x480")
        window.grab_set()

        ctk.CTkLabel(
            window,
            text="Add New Doctor",
            font=("Arial", 24, "bold")
        ).pack(pady=20)

        fields = {}

        for label in [
            "Doctor ID",
            "Doctor Name",
            "Speciality",
            "Daily Quota"
        ]:
            ctk.CTkLabel(window, text=label).pack(anchor="w", padx=40)

            entry = ctk.CTkEntry(window, width=330)
            entry.pack(pady=5)

            fields[label] = entry

        def save():
            try:
                doctor_id = int(fields["Doctor ID"].get())
                quota = int(fields["Daily Quota"].get())
                name = fields["Doctor Name"].get().strip()
                speciality = fields["Speciality"].get().strip()

                if not name or not speciality:
                    raise ValueError

            except ValueError:
                messagebox.showerror("Error", "Please enter valid information.")
                return

            result = backend.hms_add_doctor(
                doctor_id,
                name.encode("utf-8"),
                speciality.encode("utf-8"),
                quota
            )

            if result == 1:
                messagebox.showinfo("Success", "Doctor added successfully!")
                window.destroy()
                self.show_page("Doctors")
            elif result == -1:
                messagebox.showerror("Error", "Doctor ID already exists.")
            else:
                messagebox.showerror("Error", "Invalid data or list is full.")

        ctk.CTkButton(
            window,
            text="Save Doctor",
            command=save
        ).pack(pady=20)

    # ================= PATIENTS =================

    def show_patients(self):
        self.page_title("Patients Management")

        ctk.CTkButton(
            self.main_area,
            text="+ Add Patient",
            command=self.add_patient_window
        ).pack(anchor="w", padx=35, pady=8)

        rows = [
            [p["id"], p["name"], p["age"], p["gender"]]
            for p in get_patients()
        ]

        self.create_table(
            ["ID", "Name", "Age", "Gender"],
            rows
        )

    def add_patient_window(self):

        window = ctk.CTkToplevel(self)
        window.title("Add Patient")
        window.geometry("420x450")
        window.grab_set()

        ctk.CTkLabel(
            window,
            text="Add New Patient",
            font=("Arial", 24, "bold")
        ).pack(pady=20)

        fields = {}

        for label in ["Patient ID", "Patient Name", "Age"]:
            ctk.CTkLabel(window, text=label).pack(anchor="w", padx=40)

            entry = ctk.CTkEntry(window, width=330)
            entry.pack(pady=5)

            fields[label] = entry

        ctk.CTkLabel(window, text="Gender").pack(anchor="w", padx=40)

        gender = ctk.CTkOptionMenu(
            window,
            values=["Male", "Female"]
        )
        gender.pack(pady=8)

        def save():
            try:
                patient_id = int(fields["Patient ID"].get())
                age = int(fields["Age"].get())
                name = fields["Patient Name"].get().strip()

                if not name:
                    raise ValueError

            except ValueError:
                messagebox.showerror("Error", "Please enter valid information.")
                return

            gender_value = 0 if gender.get() == "Male" else 1

            result = backend.hms_add_patient(
                patient_id,
                name.encode("utf-8"),
                age,
                gender_value
            )

            if result == 1:
                messagebox.showinfo("Success", "Patient added successfully!")
                window.destroy()
                self.show_page("Patients")
            elif result == -1:
                messagebox.showerror("Error", "Patient ID already exists.")
            else:
                messagebox.showerror("Error", "Invalid data or list is full.")

        ctk.CTkButton(
            window,
            text="Save Patient",
            command=save
        ).pack(pady=20)

    # ================= APPOINTMENTS =================

    def show_appointments(self):
        self.page_title("Appointments Management")

        buttons = ctk.CTkFrame(self.main_area, fg_color="transparent")
        buttons.pack(anchor="w", padx=35, pady=8)

        ctk.CTkButton(
            buttons,
            text="+ Book Appointment",
            command=self.book_window
        ).pack(side="left", padx=5)

        ctk.CTkButton(
            buttons,
            text="Cancel Appointment",
            fg_color="#B83240",
            command=self.cancel_window
        ).pack(side="left", padx=5)

        doctors = {d["id"]: d["name"] for d in get_doctors()}
        patients = {p["id"]: p["name"] for p in get_patients()}

        rows = []

        for a in get_appointments():
            rows.append([
                a["id"],
                f'{patients.get(a["patient"], "Unknown")} ({a["patient"]})',
                f'{doctors.get(a["doctor"], "Unknown")} ({a["doctor"]})',
                "Active" if a["active"] else "Cancelled",
                "Completed" if a["completed"] else "Pending"
            ])

        self.create_table(
            ["Appointment ID", "Patient", "Doctor", "Status", "Report"],
            rows
        )

    def book_window(self):

        doctors = get_doctors()
        patients = get_patients()

        if not doctors or not patients:
            messagebox.showwarning(
                "Missing Data",
                "Add at least one doctor and one patient first."
            )
            return

        window = ctk.CTkToplevel(self)
        window.title("Book Appointment")
        window.geometry("420x350")
        window.grab_set()

        ctk.CTkLabel(
            window,
            text="Book Appointment",
            font=("Arial", 23, "bold")
        ).pack(pady=20)

        ctk.CTkLabel(window, text="Patient").pack()

        patient_map = {
            f'{p["id"]} - {p["name"]}': p["id"]
            for p in patients
        }

        patient_menu = ctk.CTkOptionMenu(
            window,
            values=list(patient_map.keys())
        )
        patient_menu.pack(pady=10)

        ctk.CTkLabel(window, text="Doctor").pack()

        doctor_map = {
            f'{d["id"]} - {d["name"]} ({d["speciality"]})': d["id"]
            for d in doctors
        }

        doctor_menu = ctk.CTkOptionMenu(
            window,
            values=list(doctor_map.keys())
        )
        doctor_menu.pack(pady=10)

        def book():
            patient_id = patient_map[patient_menu.get()]
            doctor_id = doctor_map[doctor_menu.get()]

            result = backend.hms_book_appointment(
                patient_id, doctor_id
            )

            if result > 0:
                messagebox.showinfo(
                    "Success",
                    f"Appointment booked. ID: {result}"
                )
                window.destroy()
                self.show_page("Appointments")

            elif result == -2:
                messagebox.showerror(
                    "Quota Full",
                    "This doctor has no available quota."
                )
            else:
                messagebox.showerror(
                    "Error",
                    "Could not book appointment."
                )

        ctk.CTkButton(
            window,
            text="Confirm Booking",
            command=book
        ).pack(pady=20)

    def cancel_window(self):

        window = ctk.CTkToplevel(self)
        window.title("Cancel Appointment")
        window.geometry("350x220")
        window.grab_set()

        ctk.CTkLabel(
            window,
            text="Enter Appointment ID",
            font=("Arial", 18, "bold")
        ).pack(pady=20)

        entry = ctk.CTkEntry(window, placeholder_text="Appointment ID")
        entry.pack(pady=10)

        def cancel():
            try:
                appointment_id = int(entry.get())
            except ValueError:
                messagebox.showerror("Error", "Enter a valid ID.")
                return

            result = backend.hms_cancel_appointment(appointment_id)

            if result == 1:
                messagebox.showinfo("Success", "Appointment cancelled.")
                window.destroy()
                self.show_page("Appointments")
            elif result == -1:
                messagebox.showwarning("Warning", "Already cancelled.")
            else:
                messagebox.showerror("Error", "Appointment not found.")

        ctk.CTkButton(
            window,
            text="Cancel Appointment",
            fg_color="#B83240",
            command=cancel
        ).pack(pady=15)

    # ================= REPORTS =================

    def show_reports(self):
        self.page_title("Reports & History")

        buttons = ctk.CTkFrame(self.main_area, fg_color="transparent")
        buttons.pack(anchor="w", padx=35, pady=8)

        ctk.CTkButton(
            buttons,
            text="Add Doctor Report",
            command=self.report_window
        ).pack(side="left", padx=5)

        ctk.CTkButton(
            buttons,
            text="Patient History",
            command=self.patient_history_window
        ).pack(side="left", padx=5)

        ctk.CTkButton(
            buttons,
            text="Doctor History",
            command=self.doctor_history_window
        ).pack(side="left", padx=5)

        doctors = {d["id"]: d["name"] for d in get_doctors()}
        patients = {p["id"]: p["name"] for p in get_patients()}

        rows = []

        for a in get_appointments():
            if a["report"]:
                rows.append([
                    a["id"],
                    patients.get(a["patient"], "Unknown"),
                    doctors.get(a["doctor"], "Unknown"),
                    a["report"]
                ])

        self.create_table(
            ["Appointment ID", "Patient", "Doctor", "Doctor Report"],
            rows
        )

    def report_window(self):

        window = ctk.CTkToplevel(self)
        window.title("Add Doctor Report")
        window.geometry("450x350")
        window.grab_set()

        ctk.CTkLabel(
            window,
            text="Doctor Report",
            font=("Arial", 23, "bold")
        ).pack(pady=20)

        appointment_entry = ctk.CTkEntry(
            window,
            placeholder_text="Appointment ID",
            width=330
        )
        appointment_entry.pack(pady=10)

        report_entry = ctk.CTkTextbox(
            window,
            width=330,
            height=110
        )
        report_entry.pack(pady=10)

        def save():
            try:
                appointment_id = int(appointment_entry.get())
            except ValueError:
                messagebox.showerror("Error", "Enter a valid appointment ID.")
                return

            report = report_entry.get("1.0", "end").strip()

            result = backend.hms_add_report(
                appointment_id,
                report.encode("utf-8")
            )

            if result == 1:
                messagebox.showinfo("Success", "Report saved successfully.")
                window.destroy()
                self.show_page("Reports")
            elif result == -1:
                messagebox.showerror(
                    "Error",
                    "Cannot add a report to a cancelled appointment."
                )
            else:
                messagebox.showerror("Error", "Appointment or report is invalid.")

        ctk.CTkButton(
            window,
            text="Save Report",
            command=save
        ).pack(pady=10)

    def history_window(self, kind):

        window = ctk.CTkToplevel(self)
        window.title(f"{kind} History")
        window.geometry("700x500")
        window.grab_set()

        ctk.CTkLabel(
            window,
            text=f"{kind} History",
            font=("Arial", 23, "bold")
        ).pack(pady=20)

        entry = ctk.CTkEntry(
            window,
            placeholder_text=f"Enter {kind} ID",
            width=300
        )
        entry.pack(pady=10)

        result_frame = ctk.CTkScrollableFrame(
            window,
            width=620,
            height=300
        )
        result_frame.pack(padx=20, pady=10, fill="both", expand=True)

        def search():
            for widget in result_frame.winfo_children():
                widget.destroy()

            try:
                record_id = int(entry.get())
            except ValueError:
                messagebox.showerror("Error", "Enter a valid ID.")
                return

            matches = []

            for a in get_appointments():
                if kind == "Patient" and a["patient"] == record_id:
                    matches.append(a)
                elif kind == "Doctor" and a["doctor"] == record_id:
                    matches.append(a)

            if not matches:
                ctk.CTkLabel(
                    result_frame,
                    text="No history found.",
                    text_color=MUTED
                ).pack(pady=20)
                return

            for a in matches:
                status = "Active" if a["active"] else "Cancelled"

                report = a["report"] if a["report"] else "No report"

                ctk.CTkLabel(
                    result_frame,
                    text=(
                        f'Appointment: {a["id"]}   |   '
                        f'Status: {status}\n'
                        f'Report: {report}'
                    ),
                    justify="left",
                    anchor="w"
                ).pack(fill="x", padx=10, pady=8)

        ctk.CTkButton(
            window,
            text="Search History",
            command=search
        ).pack(pady=10)

    def patient_history_window(self):
        self.history_window("Patient")

    def doctor_history_window(self):
        self.history_window("Doctor")


# ================= RUN =================

if __name__ == "__main__":
    app = HospitalApp()
    app.mainloop()
