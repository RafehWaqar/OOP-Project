#include <iostream>
#include <fstream>
#include "Storage.h"
#include "Patient.h"
#include "Doctor.h"
#include "Admin.h"
#include "Appointment.h"
#include "Bill.h"
#include "Prescription.h"
#include "FileHandler.h"
#include "AuthManager.h"
#include "PatientController.h"
#include "DoctorController.h"
#include "AdminController.h"
#include "HospitalException.h"
using namespace std;

void ensureFilesExist();
void loadAll(Storage<Patient>&, Storage<Doctor>&, Admin&,
    Storage<Appointment>&, Storage<Bill>&,
    Storage<Prescription>&);
void mainMenu(Storage<Patient>&, Storage<Doctor>&, Admin&,
    Storage<Appointment>&, Storage<Bill>&,
    Storage<Prescription>&);
void handlePatientLogin(Storage<Patient>&, Storage<Doctor>&,
    Storage<Appointment>&, Storage<Bill>&,
    Storage<Prescription>&);
void handleDoctorLogin(Storage<Doctor>&, Storage<Patient>&,
    Storage<Appointment>&, Storage<Prescription>&,
    Storage<Bill>&);
void handleAdminLogin(Admin&, Storage<Patient>&, Storage<Doctor>&,
    Storage<Appointment>&, Storage<Bill>&,
    Storage<Prescription>&);


int main() {
    Storage<Patient>      patients;
    Storage<Doctor>       doctors;
    Admin                 admin;
    Storage<Appointment>  appointments;
    Storage<Bill>         bills;
    Storage<Prescription> prescriptions;

    ensureFilesExist();
    loadAll(patients, doctors, admin, appointments, bills, prescriptions);
    mainMenu(patients, doctors, admin, appointments, bills, prescriptions);

    return 0;
}

void ensureFilesExist() {
    const char* files[] = {
        "patients.txt", "doctors.txt", "admin.txt",
        "appointments.txt", "bills.txt", "prescriptions.txt",
        "security_log.txt", "discharged.txt"
    };

    for (int i = 0; i < 8; ++i) {
        ofstream f(files[i], std::ios::app);
        f.close();
    }

    std::ifstream check("admin.txt");
    bool empty = (check.peek() == std::ifstream::traits_type::eof());
    check.close();

    if (empty) {
        std::ofstream adminFile("admin.txt");
        if (adminFile.is_open()) {
            adminFile << "1,Admin,admin123\n";
            adminFile.close();
        }
    }
}

void loadAll(Storage<Patient>& patients,
    Storage<Doctor>& doctors,
    Admin& admin,
    Storage<Appointment>& appointments,
    Storage<Bill>& bills,
    Storage<Prescription>& prescriptions) {
    try {
        FileHandler::loadPatients(patients); 
    }
    catch (FileNotFoundException& e) { 
        cout << e.what() << endl; 
    }

    try { 
        FileHandler::loadDoctors(doctors);
    }
    catch (FileNotFoundException& e) { 
        std::cout << e.what() << endl; }

    try {
        FileHandler::loadAdmin(admin);
    }
    catch (FileNotFoundException& e) {
        cout << e.what() << endl; }
    try { 
        FileHandler::loadAppointments(appointments);
    }
    catch (FileNotFoundException& e) { 
        cout << e.what() << endl;
    }
    try {
        FileHandler::loadBills(bills);
    }
    catch (FileNotFoundException& e) {
        cout << e.what() << endl; 
    }
    try {
        FileHandler::loadPrescriptions(prescriptions);
    }
    catch (FileNotFoundException& e) {
        cout << e.what() << endl;
    }
}

void mainMenu(Storage<Patient>& patients,
    Storage<Doctor>& doctors,
    Admin& admin,
    Storage<Appointment>& appointments,
    Storage<Bill>& bills,
    Storage<Prescription>& prescriptions) {
    int choice;
    do {
        cout << "\nWelcome to MediCore Hospital Management System\n";
        cout << "===============================================\n";
        cout << "Login as:\n";
        cout << "1. Patient\n";
        cout << "2. Doctor\n";
        cout << "3. Admin\n";
        cout << "4. Exit\n";
        cout << "Choice: ";
        cin >> choice;
        if (choice == 1) {
            handlePatientLogin(patients, doctors, appointments,
                bills, prescriptions);
        }
        else if (choice == 2) {
            handleDoctorLogin(doctors, patients, appointments,
                prescriptions, bills);
        }
        else if (choice == 3) {
            handleAdminLogin(admin, patients, doctors, appointments,
                bills, prescriptions);
        }
        else if (choice == 4) {
            cout << "Goodbye!" << endl;
            break;
        }
        else {
            cout << "Invalid choice. Please enter 1-4." << endl;
        }
    } while (1);
}

void handlePatientLogin(Storage<Patient>& patients,
    Storage<Doctor>& doctors,
    Storage<Appointment>& appointments,
    Storage<Bill>& bills,
    Storage<Prescription>& prescriptions) {
    Patient* p = AuthManager::loginPatient(patients, "Patient");
    if (!p) return;
    PatientController ctrl(*p, patients, doctors, appointments,
        bills, prescriptions);
    ctrl.run();
}

void handleDoctorLogin(Storage<Doctor>& doctors,
    Storage<Patient>& patients,
    Storage<Appointment>& appointments,
    Storage<Prescription>& prescriptions,
    Storage<Bill>& bills) {
    Doctor* d = AuthManager::loginDoctor(doctors, "Doctor");
    if (!d) return;
    DoctorController ctrl(*d, patients, appointments, prescriptions, bills);
    ctrl.run();
}

void handleAdminLogin(Admin& admin,
    Storage<Patient>& patients,
    Storage<Doctor>& doctors,
    Storage<Appointment>& appointments,
    Storage<Bill>& bills,
    Storage<Prescription>& prescriptions) {
    if (!AuthManager::loginAdmin(admin, "Admin")) return;
    AdminController ctrl(admin, patients, doctors, appointments,
        bills, prescriptions);
    ctrl.run();
}