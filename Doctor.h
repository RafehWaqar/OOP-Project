#ifndef DOCTOR_H
#define DOCTOR_H

#include "Person.h"

class Doctor : public Person {
private:
    char specialization[51];
    double fee;

public:
    Doctor();
    Doctor(int id, const char* name, const char* spec,
        const char* contact, const char* password, double fee);

   
    const char* getSpecialization() const;
    double getFee() const;

    void setSpecialization(const char* s);
    void setFee(double f);

    bool operator==(const Doctor& other) const;
    friend std::ostream& operator<<(std::ostream& os, const Doctor& d);

    void displayMenu() override;
    void displayInfo() const override;
};

#endif