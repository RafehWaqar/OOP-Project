#include "Doctor.h"
#include <iostream>

static void cpStr(char* dst, const char* src, int maxLen) {
    int i = 0;
    while (i < maxLen - 1 && src[i] != '\0') { dst[i] = src[i]; ++i; }
    dst[i] = '\0';
}

Doctor::Doctor() : Person(), fee(0.0) { 
    specialization[0] = '\0'; 
}

Doctor::Doctor(int id, const char* n, const char* s,
    const char* c, const char* p, double f)
    : Person(id, n, c, p), fee(f) {
    cpStr(specialization, s, 51);
}

const char* Doctor::getSpecialization() const { 
    return specialization;
}
double Doctor::getFee() const { 
    return fee; 
}


void Doctor::setSpecialization(const char* s) { 
    cpStr(specialization, s, 51); 
}
void Doctor::setFee(double f) {
    fee = f;
}

bool Doctor::operator==(const Doctor& other) const {
    return id == other.id;
}

std::ostream& operator<<(std::ostream& os, const Doctor& d) {
    os << std::left
        << "ID: " << d.id << " | "
        << "Name: " << d.name << " | "
        << "Spec: " << d.specialization << " | "
        << "Contact: " << d.contact << " | "
        << "Fee: PKR " << std::fixed << std::setprecision(2) << d.fee;
    return os;
}

void Doctor::displayMenu() {

}
void Doctor::displayInfo() const {
    std::cout << *this << "\n"; 
}