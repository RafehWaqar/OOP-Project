#include "DoctorController.h"
#include <cstdio>
#include <iostream>
using namespace std;
static bool seq(const char* a, const char* b) {
    int i = 0;
    while (a[i] && b[i]) { if (a[i] != b[i]) return false; ++i; }
    return a[i] == b[i];
}

DoctorController::DoctorController(Doctor& doc,
    Storage<Patient>& pts,
    Storage<Appointment>& appts,
    Storage<Prescription>& prescs,
    Storage<Bill>& bls)
    : currentDoctor(doc), patients(pts), appointments(appts),
    prescriptions(prescs), bills(bls) {
}

int DoctorController::compareDates(const char* a, const char* b) {
    auto f = [](const char* s, int p, int l) {
        int v = 0; for (int i = 0; i < l; ++i) v = v * 10 + (s[p + i] - '0'); return v;
        };
    int ay = f(a, 6, 4), am = f(a, 3, 2), ad = f(a, 0, 2);
    int by = f(b, 6, 4), bm = f(b, 3, 2), bd = f(b, 0, 2);
    if (ay != by) return ay < by ? -1 : 1;
    if (am != bm) return am < bm ? -1 : 1;
    if (ad != bd) return ad < bd ? -1 : 1;
    return 0;
}

int DoctorController::compareSlots(const char* a, const char* b) {
    auto f2 = [](const char* s, int p) { return (s[p] - '0') * 10 + (s[p + 1] - '0'); };
    int ah = f2(a, 0), am = f2(a, 3), bh = f2(b, 0), bm = f2(b, 3);
    if (ah != bh) return ah < bh ? -1 : 1;
    if (am != bm) return am < bm ? -1 : 1;
    return 0;
}

void DoctorController::sortBySlotAsc(Appointment* arr, int n) {
    for (int i = 1; i < n; ++i) {
        Appointment key = arr[i]; int j = i - 1;
        while (j >= 0 && compareSlots(arr[j].getTimeSlot(), key.getTimeSlot()) > 0)
        {
            arr[j + 1] = arr[j]; --j;
        }
        arr[j + 1] = key;
    }
}

void DoctorController::sortPrescByDateDesc(Prescription* arr, int n) {
    for (int i = 1; i < n; ++i) {
        Prescription key = arr[i]; int j = i - 1;
        while (j >= 0 && compareDates(arr[j].getDate(), key.getDate()) < 0)
        {
            arr[j + 1] = arr[j]; --j;
        }
        arr[j + 1] = key;
    }
}

void DoctorController::viewTodayAppointments() {
    char today[11];
    FileHandler::getTodayDate(today);

    Appointment local[100]; int n = 0;
    for (int i = 0; i < appointments.size(); ++i) {
        Appointment& a = appointments.get(i);
        if (a.getDoctorId() == currentDoctor.getId() && seq(a.getDate(), today))
            local[n++] = a;
    }
    if (n == 0) {
        cout << "No appointments scheduled for today." << endl; 
        return; 
    }

    sortBySlotAsc(local, n);
    cout << "Appt ID Patient Name Slot Status" << endl;
    cout << "-------------------------------------------------------" << endl;
    for (int i = 0; i < n; ++i) {
        Patient* p = patients.findById(local[i].getPatientId());
        cout << local[i].getId();
        if (p) {
            cout << " " << p->getName();
        } 
        else {
            cout << " Unknown ";
        }
        cout << local[i].getTimeSlot() << " " << local[i].getStatus();
    }
}

void DoctorController::markComplete() {
    char today[11]; FileHandler::getTodayDate(today);

    Appointment* pending[100]; int pc = 0;
    for (int i = 0; i < appointments.size(); ++i) {
        Appointment& a = appointments.get(i);
        if (a.getDoctorId() == currentDoctor.getId() &&
            seq(a.getDate(), today) && seq(a.getStatus(), "pending"))
            pending[pc++] = &a;
    }
    if (pc == 0) { 
        cout << "No pending appointments today." << endl;
        return; 
    }

    cout << endl << "Pending today : " << endl;
    for (int i = 0; i < pc; ++i) {
        Patient* p = patients.findById(pending[i]->getPatientId());
        cout << pending[i]->getId();
        if (p) {
            cout << " " << p->getName();
        }
        else {
           cout << " Unknown ";
        }
        cout << pending[i]->getTimeSlot() << endl;
    }

    int apptId;
    cout << "Enter Appointment ID : ";
    cin >> apptId;

    Appointment* target = nullptr;
    for (int i = 0; i < pc; ++i)
        if (pending[i]->getId() == apptId) { target = pending[i]; break; }

    if (!target) { 
        cout << "Invalid appointment ID." << endl;
        return; 
    }
    target->setStatus("completed");
    FileHandler::saveAllAppointments(appointments);
    cout << "Appointment marked as completed." << endl;
}

void DoctorController::markNoShow() {
    char today[11]; FileHandler::getTodayDate(today);

    Appointment* pending[100]; int pc = 0;
    for (int i = 0; i < appointments.size(); ++i) {
        Appointment& a = appointments.get(i);
        if (a.getDoctorId() == currentDoctor.getId() &&
            seq(a.getDate(), today) && seq(a.getStatus(), "pending"))
            pending[pc++] = &a;
    }
    if (pc == 0) { 
        cout << "No pending appointments today." << endl; 
        return; 
    }

    cout << endl << "Pending today:" << endl;
    for (int i = 0; i < pc; ++i) {
        Patient* p = patients.findById(pending[i]->getPatientId());
        cout << pending[i]->getId();
        if (p) {
           cout << " " << p->getName();
        }
        else {
            cout << " Unknown ";
        }
        cout << pending[i]->getTimeSlot() << endl;
    }

    int apptId;
    cout << "Enter Appointment ID : ";
    cin >> apptId;

    Appointment* target = nullptr;
    for (int i = 0; i < pc; ++i)
        if (pending[i]->getId() == apptId) { target = pending[i]; break; }

    if (!target) { 
        cout << "Invalid appointment ID." << endl;
        return; 
    }
    target->setStatus("no_show");
    FileHandler::saveAllAppointments(appointments);

    for (int i = 0; i < bills.size(); ++i) {
        Bill& b = bills.get(i);
        if (b.getAppointmentId() == apptId && seq(b.getStatus(), "unpaid"))
            b.setStatus("cancelled");
    }
    FileHandler::saveAllBills(bills);
    cout << "Appointment marked as no-show." << endl;
}

void DoctorController::writePrescription() {
    int apptId;
    cout << "Enter Appointment ID: ";
    cin >> apptId;

    Appointment* appt = nullptr;
    for (int i = 0; i < appointments.size(); ++i) {
        Appointment& a = appointments.get(i);
        if (a.getId() == apptId && a.getDoctorId() == currentDoctor.getId()
            && seq(a.getStatus(), "completed")) {
            appt = &a; break;
        }
    }
    if (!appt) { 
        cout << "Invalid appointment or not completed." << endl;
        return;
    }

    for (int i = 0; i < prescriptions.size(); ++i)
        if (prescriptions.get(i).getAppointmentId() == apptId) {
            cout << "Prescription already written for this appointment." << endl;
            return;
        }

    char meds[501];
    cout << "Enter medicines (format: MedicineName Dosage; e.g. Paracetamol 500mg;Amoxicillin 250mg): ";
    cin >> meds;

    char notes[301];
    cout << "Enter notes (max 300 chars): ";
    cin >> notes;

    int newId = prescriptions.maxId() + 1;
    Prescription pr(newId, apptId, appt->getPatientId(),
        currentDoctor.getId(), appt->getDate(), meds, notes);
    prescriptions.add(pr);
    FileHandler::appendPrescription(pr);
    cout << "Prescription saved." << endl;
}

void DoctorController::viewPatientHistory() {
    int patId;
    cout << "Enter Patient ID: ";
    cin >> patId;

    
    if (!patients.findById(patId)) {
        cout << "Access denied. You can only view records of your own patients." << endl;
        return;
    }
    bool hasCompleted = false;
    for (int i = 0; i < appointments.size(); ++i) {
        const Appointment& a = appointments.get(i);
        if (a.getPatientId() == patId && a.getDoctorId() == currentDoctor.getId()
            && seq(a.getStatus(), "completed")) {
            hasCompleted = true; break;
        }
    }
    if (!hasCompleted) {
        cout << "Access denied. You can only view records of your own patients." << endl;
        return;
    }

    Prescription local[100]; int n = 0;
    for (int i = 0; i < prescriptions.size(); ++i) {
        const Prescription& pr = prescriptions.get(i);
        if (pr.getPatientId() == patId && pr.getDoctorId() == currentDoctor.getId())
            local[n++] = pr;
    }
    if (n == 0) { 
        cout << "No prescriptions found." << endl; 
        return; 
    }

    sortPrescByDateDesc(local, n);
    cout << "Date Medicines Notes" << endl;
    cout << "--------------------------------------------------------------" << endl;
    for (int i = 0; i < n; ++i)
      cout << local[i].getDate() << " " << local[i].getMedicines() << " " << local[i].getNotes() << endl;
} 

void DoctorController::run() {
    int choice;
    do {
        cout << endl << "Welcome, Dr. " << currentDoctor.getName() << " | Specialization: " << currentDoctor.getSpecialization() << endl;
        cout << "===============================================" << endl;
        cout << "1. View Today's Appointments" << endl;
        cout << "2. Mark Appointment Complete" << endl;
        cout << "3. Mark Appointment No-Show" << endl;
        cout << "4. Write Prescription" << endl;
        cout << "5. View Patient Medical History" << endl;
        cout << "6. Logout" << endl;
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1) { 
            viewTodayAppointments();
        }
        else if (choice == 2) {
            markComplete();
        }
        else if (choice == 3) {
            markNoShow();
        }
        else if (choice == 4) {
            writePrescription();
        }
        else if (choice == 5) {
            viewPatientHistory();
        }
        else if (choice == 6) {
            cout << "Logging out..." << endl;
            break;
        }
        else {
            cout << "Invalid choice." << endl;
        }
    } while (1);
}