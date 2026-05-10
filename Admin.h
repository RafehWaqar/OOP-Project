#ifndef ADMIN_H
#define ADMIN_H

#include "Person.h"

class Admin : public Person {
public:
    Admin();
    Admin(int id, const char* name, const char* password);
    void displayMenu()       override;
    void displayInfo() const override;
};

#endif