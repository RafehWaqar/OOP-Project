#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include "Storage.h"
#include "Patient.h"
#include "Doctor.h"
#include "Admin.h"
#include "Appointment.h"
#include "Bill.h"
#include "Prescription.h"


class FileHandler {
public:
    static void loadPatients(Storage<Patient>& store);
    static void loadDoctors(Storage<Doctor>& store);
    static void loadAdmin(Admin& admin);
    static void loadAppointments(Storage<Appointment>& store);
    static void loadBills(Storage<Bill>& store);
    static void loadPrescriptions(Storage<Prescription>& store);

    static void appendPatient(const Patient& p);
    static void appendDoctor(const Doctor& d);
    static void appendAppointment(const Appointment& a);
    static void appendBill(const Bill& b);
    static void appendPrescription(const Prescription& p);

    static void saveAllPatients(const Storage<Patient>& store);
    static void saveAllDoctors(const Storage<Doctor>& store);
    static void saveAllAppointments(const Storage<Appointment>& store);
    static void saveAllBills(const Storage<Bill>& store);
    static void saveAllPrescriptions(const Storage<Prescription>& store);

    static void deletePatientCascade(int patientId,
        Storage<Patient>& patients,
        Storage<Appointment>& appts,
        Storage<Bill>& bills,
        Storage<Prescription>& prescriptions);

    static void archivePatient(int patientId,
        const Storage<Patient>& patients,
        const Storage<Appointment>& appts,
        const Storage<Bill>& bills,
        const Storage<Prescription>& prescriptions);

    static void logSecurityEvent(const char* timestamp, const char* role,
        const char* enteredId, const char* result);
    static void displaySecurityLog();

    static void getTodayDate(char* buf);   
    static int  getCurrentYear();

    static double daysBetweenDateAndToday(const char* date);
};

#endif