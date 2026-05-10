#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include <iostream>

class Appointment {
private:
    int id;
    int patientId;
    int doctorId;
    char date[11];      
    char timeSlot[6];  
    char status[12];    

public:
    Appointment();
    Appointment(int id, int patientId, int doctorId,
        const char* date, const char* timeSlot, const char* status);

    int getId() const;
    int getPatientId() const;
    int getDoctorId()  const;
    const char* getDate() const;
    const char* getTimeSlot() const;
    const char* getStatus() const;

    void setId(int i);
    void setPatientId(int pid);
    void setDoctorId(int did);
    void setDate(const char* d);
    void setTimeSlot(const char* t);
    void setStatus(const char* s);

    bool operator==(const Appointment& other) const;
    friend std::ostream& operator<<(std::ostream& os, const Appointment& a);
};

#endif