#include "Person.h"

static void copyStr(char* dst, const char* src, int maxLen) {
    int i = 0;
    while (i < maxLen - 1 && src[i] != '\0') { dst[i] = src[i]; ++i; }
    dst[i] = '\0';
}

Person::Person() : id(0) {
    name[0] = contact[0] = password[0] = '\0';
}

Person::Person(int id, const char* n, const char* c, const char* p) : id(id) {
    copyStr(name, n, 51);
    copyStr(contact, c, 12);
    copyStr(password, p, 51);
}

int Person::getId() const { 
    return id; 
}
const char* Person::getName() const { 
    return name;
}
const char* Person::getContact() const {
    return contact;
}
const char* Person::getPassword() const {
    return password; 
}

void Person::setId(int i) {
    id = i; 
}
void Person::setName(const char* n) { 
    copyStr(name, n, 51);
}
void Person::setContact(const char* c) { 
    copyStr(contact, c, 12);
}
void Person::setPassword(const char* p) { 
    copyStr(password, p, 51); 
}