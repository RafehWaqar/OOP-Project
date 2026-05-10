#include "AuthManager.h"
#include <cstdio>
#include <ctime>
#include <iostream>
using namespace std;

bool AuthManager::strEq(const char* a, const char* b) {
    int i = 0;
    while (a[i] && b[i]) { if (a[i] != b[i]) return false; ++i; }
    return a[i] == b[i];
}

void AuthManager::buildTimestamp(char* buf) {
    time_t t = time(nullptr);
    tm     lt;
    localtime_s(&lt, &t); 

    int mon = lt.tm_mon + 1;
    int yr = lt.tm_year + 1900;

    buf[0] = (char)('0' + lt.tm_mday / 10);
    buf[1] = (char)('0' + lt.tm_mday % 10);
    buf[2] = '-';
    buf[3] = (char)('0' + mon / 10);
    buf[4] = (char)('0' + mon % 10);
    buf[5] = '-';
    buf[6] = (char)('0' + yr / 1000);
    buf[7] = (char)('0' + (yr / 100) % 10);
    buf[8] = (char)('0' + (yr / 10) % 10);
    buf[9] = (char)('0' + yr % 10);
    buf[10] = ' ';
    buf[11] = (char)('0' + lt.tm_hour / 10);
    buf[12] = (char)('0' + lt.tm_hour % 10);
    buf[13] = ':';
    buf[14] = (char)('0' + lt.tm_min / 10);
    buf[15] = (char)('0' + lt.tm_min % 10);
    buf[16] = ':';
    buf[17] = (char)('0' + lt.tm_sec / 10);
    buf[18] = (char)('0' + lt.tm_sec % 10);
    buf[19] = '\0';
}

Patient* AuthManager::loginPatient(Storage<Patient>& patients, const char* role) {
    int  attempts = 0;
    char sid[16], pass[51], ts[32];

    while (attempts < 3) {
        cout << "Enter Patient ID: ";
        cin >> sid;
        cout << "Enter Password:   ";
        cin >> pass;

        int id = 0;
        for (int i = 0; sid[i] >= '0' && sid[i] <= '9'; ++i) id = id * 10 + (sid[i] - '0');

        Patient* p = patients.findById(id);
        if (p && strEq(p->getPassword(), pass)) {
            buildTimestamp(ts);
            FileHandler::logSecurityEvent(ts, role, sid, "SUCCESS");
            return p;
        }
        buildTimestamp(ts);
        FileHandler::logSecurityEvent(ts, role, sid, "FAILED");
        ++attempts;
        cout << "Invalid ID or password. Attempt " << attempts << endl;
    }
    cout << "Account locked. Contact admin." << endl;
    return nullptr;
}

Doctor* AuthManager::loginDoctor(Storage<Doctor>& doctors, const char* role) {
    int  attempts = 0;
    char sid[16], pass[51], ts[32];

    while (attempts < 3) {
        cout << "Enter Doctor ID: ";
        cin >> sid;
        cout << "Enter Password:  ";
        cin >> pass;

        int id = 0;
        for (int i = 0; sid[i] >= '0' && sid[i] <= '9'; ++i) id = id * 10 + (sid[i] - '0');

        Doctor* d = doctors.findById(id);
        if (d && strEq(d->getPassword(), pass)) {
            buildTimestamp(ts);
            FileHandler::logSecurityEvent(ts, role, sid, "SUCCESS");
            return d;
        }
        buildTimestamp(ts);
        FileHandler::logSecurityEvent(ts, role, sid, "FAILED");
        ++attempts;
        cout << "Invalid ID or password. Attempt " << attempts << endl;
    }
    cout << "Account locked. Contact admin." << endl;
    return nullptr;
}

bool AuthManager::loginAdmin(Admin& admin, const char* role) {
    int  attempts = 0;
    char sid[16], pass[51], ts[32];

    while (attempts < 3) {
        cout << "Enter Admin ID: ";
        cin >> sid;
        cout << "Enter Password: ";
        cin >> pass;

        int id = 0;
        for (int i = 0; sid[i] >= '0' && sid[i] <= '9'; ++i) id = id * 10 + (sid[i] - '0');

        if (admin.getId() == id && strEq(admin.getPassword(), pass)) {
            buildTimestamp(ts);
            FileHandler::logSecurityEvent(ts, role, sid, "SUCCESS");
            return true;
        }
        buildTimestamp(ts);
        FileHandler::logSecurityEvent(ts, role, sid, "FAILED");
        ++attempts;
        cout << "Invalid ID or password. Attempt " << attempts << endl;
    }
    cout << "Account locked. Contact admin." << endl;
    return false;
}