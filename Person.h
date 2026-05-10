#ifndef PERSON_H
#define PERSON_H

#include <iostream>

class Person {
protected:
    int id;
    char name[51];
    char contact[12];
    char password[51];

public:
    Person();
    Person(int id, const char* name, const char* contact, const char* password);
    virtual ~Person() {}

    int getId() const;
    const char* getName() const;
    const char* getContact() const;
    const char* getPassword() const;

    void setId(int id);
    void setName(const char* n);
    void setContact(const char* c);
    void setPassword(const char* p);

    virtual void displayMenu() = 0;
    virtual void displayInfo() const = 0;
};

#endif