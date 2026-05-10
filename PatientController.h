#ifndef PATIENT_CONTROLLER_H
#define PATIENT_CONTROLLER_H

#include "Patient.h"
#include "Doctor.h"
#include "Appointment.h"
#include "Bill.h"
#include "Prescription.h"
#include "Storage.h"
#include "FileHandler.h"
#include "Validator.h"
#include "HospitalException.h"

class PatientController {
private:
    Patient& currentPatient;
    Storage<Doctor>& doctors;
    Storage<Appointment>& appointments;
    Storage<Bill>& bills;
    Storage<Prescription>& prescriptions;
    Storage<Patient>& patients;

    void bookAppointment();
    void cancelAppointment();
    void viewAppointments();
    void viewMedicalRecords();
    void viewBills();
    void payBill();
    void topUpBalance();

    void displayAvailableSlots(int doctorId, const char* date);
    bool slotTaken(int doctorId, const char* date, const char* slot);
    void sortAppointmentsByDateAsc(Appointment* arr, int n);
    void sortPrescriptionsByDateDesc(Prescription* arr, int n);
    int compareDates(const char* a, const char* b);
    void buildTimestamp(char* buf); 

public:
    PatientController(Patient& p,
        Storage<Patient>& patients,
        Storage<Doctor>& doctors,
        Storage<Appointment>& appointments,
        Storage<Bill>& bills,
        Storage<Prescription>& prescriptions);

    void run(); 
};

#endif