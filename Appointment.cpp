#include "Appointment.h"
#include <iostream>

static void cpStr(char* dst, const char* src, int maxLen) {
    int i = 0;
    while (i < maxLen - 1 && src[i] != '\0') { dst[i] = src[i]; ++i; }
    dst[i] = '\0';
}

static bool strEq(const char* a, const char* b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return false;
        ++i;
    }
    return a[i] == b[i];
}
Appointment::Appointment() : id(0), patientId(0), doctorId(0) {
    date[0] = timeSlot[0] = status[0] = '\0';
}

Appointment::Appointment(int id, int pid, int did,
    const char* d, const char* t, const char* s)
    : id(id), patientId(pid), doctorId(did) {
    cpStr(date, d, 11);
    cpStr(timeSlot, t, 6);
    cpStr(status, s, 12);
}

int Appointment::getId() const {
    return id; 
}
int Appointment::getPatientId() const {
    return patientId; 
}
int Appointment::getDoctorId()  const { 
    return doctorId; 
}
const char* Appointment::getDate() const {
    return date; 
}
const char* Appointment::getTimeSlot()  const { 
    return timeSlot; 
}
const char* Appointment::getStatus() const { 
    return status;
}

void Appointment::setId(int i) { 
    id = i; 
}
void Appointment::setPatientId(int pid) {
    patientId = pid;
}
void Appointment::setDoctorId(int did) { 
    doctorId = did;
}
void Appointment::setDate(const char* d) {
    cpStr(date, d, 11); 
}
void Appointment::setTimeSlot(const char* t) {
    cpStr(timeSlot, t, 6); 
}
void Appointment::setStatus(const char* s) {
    cpStr(status, s, 12);
}

bool Appointment::operator==(const Appointment& other) const {
    if (doctorId != other.doctorId)          
        return false;
    if (!strEq(date, other.date))           
        return false;
    if (!strEq(timeSlot, other.timeSlot))     
        return false;
    if (strEq(status, "cancelled"))       
        return false;
    if (strEq(other.status, "cancelled"))      
        return false;
    return true;
}

std::ostream& operator<<(std::ostream& os, const Appointment& a) {
    os << "ApptID: " << a.id
        << " | PatID: " << a.patientId
        << " | DocID: " << a.doctorId
        << " | Date: " << a.date
        << " | Slot: " << a.timeSlot
        << " | Status: " << a.status;
    return os;
}