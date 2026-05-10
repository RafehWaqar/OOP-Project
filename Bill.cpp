#include "Bill.h"

static void cpStr(char* dst, const char* src, int maxLen) {
    int i = 0;
    while (i < maxLen - 1 && src[i] != '\0') { dst[i] = src[i]; ++i; }
    dst[i] = '\0';
}

Bill::Bill() : id(0), patientId(0), appointmentId(0), amount(0.0) {
    status[0] = date[0] = '\0';
}

Bill::Bill(int id, int pid, int aid, double amt, const char* s, const char* d)
    : id(id), patientId(pid), appointmentId(aid), amount(amt) {
    cpStr(status, s, 12);
    cpStr(date, d, 11);
}

int Bill::getId() const { 
    return id;
}
int Bill::getPatientId() const { 
    return patientId; 
}
int Bill::getAppointmentId() const {
    return appointmentId; 
}
double Bill::getAmount() const { 
    return amount; 
}
const char* Bill::getStatus() const { 
    return status;
}
const char* Bill::getDate() const {
    return date; 
}

void Bill::setId(int i) { id = i; }
void Bill::setPatientId(int pid) { patientId = pid; }
void Bill::setAppointmentId(int aid) { appointmentId = aid; }
void Bill::setAmount(double a) { amount = a; }
void Bill::setStatus(const char* s) { cpStr(status, s, 12); }
void Bill::setDate(const char* d) { cpStr(date, d, 11); }