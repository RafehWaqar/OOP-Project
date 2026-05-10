#include "Admin.h"
#include <iostream>

Admin::Admin() : Person() {}

Admin::Admin(int id, const char* n, const char* p) : Person(id, n, "", p) {
}

void Admin::displayMenu() { 

}
void Admin::displayInfo() const {
    std::cout << "Admin ID: " << id << " | Name: " << name << endl;
}