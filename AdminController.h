#ifndef ADMIN_CONTROLLER_H
#define ADMIN_CONTROLLER_H

#include "Admin.h"
#include "Patient.h"
#include "Doctor.h"
#include "Appointment.h"
#include "Bill.h"
#include "Prescription.h"
#include "Storage.h"
#include "FileHandler.h"
#include "Validator.h"
#include "HospitalException.h"

class AdminController {
private:
    Admin& admin;
    Storage<Patient>& patients;
    Storage<Doctor>& doctors;
    Storage<Appointment>& appointments;
    Storage<Bill>& bills;
    Storage<Prescription>& prescriptions;

    void addDoctor();
    void removeDoctor();
    void addPatient();
    void removePatient();
    void viewAllPatients();
    void viewAllDoctors();
    void viewAllAppointments();
    void viewUnpaidBills();
    void dischargePatient();
    void viewSecurityLog();
    void generateDailyReport();

    int  unpaidBillCount(int patientId) const;
    bool hasPendingAppointments(int id, bool isPatient) const;
    bool hasUnpaidBills(int patientId) const;
    void sortAppointmentsByDateDesc(Appointment* arr, int n);
    int  compareDates(const char* a, const char* b);

public:
    AdminController(Admin& admin,
        Storage<Patient>& patients,
        Storage<Doctor>& doctors,
        Storage<Appointment>& appointments,
        Storage<Bill>& bills,
        Storage<Prescription>& prescriptions);

    void run();
};

#endif