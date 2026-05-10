#ifndef DOCTOR_CONTROLLER_H
#define DOCTOR_CONTROLLER_H

#include "Doctor.h"
#include "Patient.h"
#include "Appointment.h"
#include "Prescription.h"
#include "Bill.h"
#include "Storage.h"
#include "FileHandler.h"
#include "Validator.h"
#include "HospitalException.h"

class DoctorController {
private:
    Doctor& currentDoctor;
    Storage<Patient>& patients;
    Storage<Appointment>& appointments;
    Storage<Prescription>& prescriptions;
    Storage<Bill>& bills;

    void viewTodayAppointments();
    void markComplete();
    void markNoShow();
    void writePrescription();
    void viewPatientHistory();

    void sortBySlotAsc(Appointment* arr, int n);
    void sortPrescByDateDesc(Prescription* arr, int n);
    int  compareDates(const char* a, const char* b);
    int  compareSlots(const char* a, const char* b);

public:
    DoctorController(Doctor& doc,
        Storage<Patient>& patients,
        Storage<Appointment>& appointments,
        Storage<Prescription>& prescriptions,
        Storage<Bill>& bills);

    void run();
};

#endif