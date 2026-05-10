#include "Prescription.h"

static void cpStr(char* dst, const char* src, int maxLen) {
    int i = 0;
    while (i < maxLen - 1 && src[i] != '\0') { dst[i] = src[i]; ++i; }
    dst[i] = '\0';
}

Prescription::Prescription()
    : id(0), appointmentId(0), patientId(0), doctorId(0) {
    date[0] = medicines[0] = notes[0] = '\0';
}

Prescription::Prescription(int id, int aid, int pid, int did,
    const char* d, const char* m, const char* n)
    : id(id), appointmentId(aid), patientId(pid), doctorId(did) {
    cpStr(date, d, 11);
    cpStr(medicines, m, 501);
    cpStr(notes, n, 301);
}

int Prescription::getId() const {
    return id;
}
int Prescription::getAppointmentId() const { 
    return appointmentId;
}
int Prescription::getPatientId() const { 
    return patientId;
}
int Prescription::getDoctorId() const {
    return doctorId; 
}
const char* Prescription::getDate() const {
    return date; 
}
const char* Prescription::getMedicines() const { 
    return medicines; 
}
const char* Prescription::getNotes() const { 
    return notes;
}

void Prescription::setId(int i) { id = i; }
void Prescription::setAppointmentId(int aid) { appointmentId = aid; }
void Prescription::setPatientId(int pid) { patientId = pid; }
void Prescription::setDoctorId(int did) { doctorId = did; }
void Prescription::setDate(const char* d) { cpStr(date, d, 11); }
void Prescription::setMedicines(const char* m) { cpStr(medicines, m, 501); }
void Prescription::setNotes(const char* n) { cpStr(notes, n, 301); }