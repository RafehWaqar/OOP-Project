#ifndef BILL_H
#define BILL_H

#include <iostream>

class Bill {
private:
    int id;
    int patientId;
    int appointmentId;
    double amount;
    char status[12]; 
    char date[11];    

public:
    Bill();
    Bill(int id, int patientId, int appointmentId,
        double amount, const char* status, const char* date);

    int getId() const;
    int getPatientId() const;
    int getAppointmentId() const;
    double getAmount() const;
    const char* getStatus() const;
    const char* getDate() const;

    void setId(int i);
    void setPatientId(int pid);
    void setAppointmentId(int aid);
    void setAmount(double a);
    void setStatus(const char* s);
    void setDate(const char* d);
};

#endif