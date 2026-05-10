#ifndef PATIENT_H
#define PATIENT_H

#include "Person.h"

class Patient : public Person {
private:
    int age;
    char gender[2];   // 'M' or 'F'
    double balance;

public:
    Patient();
    Patient(int id, const char* name, int age, const char* gender,
        const char* contact, const char* password, double balance);

    int getAge() const;
    const char* getGender() const;
    double getBalance() const;

    void setAge(int a);
    void setGender(const char* g);
    void setBalance(double b);

    Patient& operator+=(double amount);
    Patient& operator-=(double amount);
    bool operator==(const Patient& other) const;
    friend std::ostream& operator<<(std::ostream& os, const Patient& p);

    void displayMenu() override;
    void displayInfo() const override;
};

#endif