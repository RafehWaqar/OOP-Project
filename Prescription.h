#ifndef PRESCRIPTION_H
#define PRESCRIPTION_H

#include <iostream>

class Prescription {
private:
    int id;
    int appointmentId;
    int patientId;
    int doctorId;
    char date[11];       
    char medicines[501]; 
    char notes[301];

public:
    Prescription();
    Prescription(int id, int appointmentId, int patientId, int doctorId, const char* date, const char* medicines, const char* notes);

    int getId() const;
    int getAppointmentId() const;
    int getPatientId() const;
    int getDoctorId() const;
    const char* getDate() const;
    const char* getMedicines() const;
    const char* getNotes() const;

    void setId(int i);
    void setAppointmentId(int aid);
    void setPatientId(int pid);
    void setDoctorId(int did);
    void setDate(const char* d);
    void setMedicines(const char* m);
    void setNotes(const char* n);
};

#endif