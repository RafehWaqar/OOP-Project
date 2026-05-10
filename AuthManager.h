#ifndef AUTH_MANAGER_H
#define AUTH_MANAGER_H

#include "Patient.h"
#include "Doctor.h"
#include "Admin.h"
#include "Storage.h"
#include "FileHandler.h"

class AuthManager {
public:
    static Patient* loginPatient(Storage<Patient>& patients, const char* role);
    static Doctor* loginDoctor(Storage<Doctor>& doctors, const char* role);
    static bool loginAdmin(Admin& admin, const char* role);

private:
    static bool strEq(const char* a, const char* b);
    static void buildTimestamp(char* buf); 
};

#endif