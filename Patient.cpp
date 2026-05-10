#include "Patient.h"
#include <iostream>
#include <iomanip>

static void cpStr(char* dst, const char* src, int maxLen) {
    int i = 0;
    while (i < maxLen - 1 && src[i] != '\0') { dst[i] = src[i]; ++i; }
    dst[i] = '\0';
}

Patient::Patient() : Person(), age(0), balance(0.0) { gender[0] = '\0'; }

Patient::Patient(int id, const char* n, int a, const char* g,
    const char* c, const char* p, double b)
    : Person(id, n, c, p), age(a), balance(b) {
    cpStr(gender, g, 2);
}

int Patient::getAge() const {
    return age;
}
const char* Patient::getGender()  const {
    return gender;
}
double Patient::getBalance() const {
    return balance; 
}


void Patient::setAge(int a) { 
    age = a; 
}
void Patient::setGender(const char* g) {
    cpStr(gender, g, 2); 
}
void Patient::setBalance(double b) { 
    balance = b; 
}

Patient& Patient::operator+=(double amount) {
    balance += amount;
    return *this;
}

Patient& Patient::operator-=(double amount) {
    balance -= amount;
    return *this;
}

bool Patient::operator==(const Patient& other) const {
    return id == other.id;
}

std::ostream& operator<<(std::ostream& os, const Patient& p) {
    os << std::left
        << "ID: " << p.id << " | "
        << "Name: " << p.name << " | "
        << "Age: " << p.age << " | "
        << "Gender: " << p.gender << " | "
        << "Contact: " << p.contact << " | "
        << "Balance: PKR " << std::fixed << std::setprecision(2) << p.balance;
    return os;
}

void Patient::displayMenu() {
}

void Patient::displayInfo() const {
    std::cout << *this << "\n";
}