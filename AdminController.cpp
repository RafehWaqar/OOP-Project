#include "AdminController.h"
#include <cstdio>
#include <ctime>
#include <iostream>
using namespace std;

static bool seq(const char* a, const char* b) {
    int i = 0;
    while (a[i] && b[i]) { if (a[i] != b[i]) return false; ++i; }
    return a[i] == b[i];
}

AdminController::AdminController(Admin& adm,
    Storage<Patient>& pts,
    Storage<Doctor>& docs,
    Storage<Appointment>& appts,
    Storage<Bill>& bls,
    Storage<Prescription>& prescs)
    : admin(adm), patients(pts), doctors(docs),
    appointments(appts), bills(bls), prescriptions(prescs) {
}

int AdminController::unpaidBillCount(int patientId) const {
    int cnt = 0;
    for (int i = 0; i < bills.size(); ++i)
        if (bills.get(i).getPatientId() == patientId && seq(bills.get(i).getStatus(), "unpaid"))
            ++cnt;
    return cnt;
}

bool AdminController::hasPendingAppointments(int id, bool isPatient) const {
    for (int i = 0; i < appointments.size(); ++i) {
        const Appointment& a = appointments.get(i);
        bool match = isPatient ? (a.getPatientId() == id) : (a.getDoctorId() == id);
        if (match && seq(a.getStatus(), "pending")) return true;
    }
    return false;
}

bool AdminController::hasUnpaidBills(int patientId) const {
    return unpaidBillCount(patientId) > 0;
}

int AdminController::compareDates(const char* a, const char* b) {
    auto f = [](const char* s, int p, int l) { int v = 0; for (int i = 0; i < l; ++i) v = v * 10 + (s[p + i] - '0'); return v; };
    int ay = f(a, 6, 4), am = f(a, 3, 2), ad = f(a, 0, 2);
    int by = f(b, 6, 4), bm = f(b, 3, 2), bd = f(b, 0, 2);
    if (ay != by) return ay < by ? -1 : 1;
    if (am != bm) return am < bm ? -1 : 1;
    if (ad != bd) return ad < bd ? -1 : 1;
    return 0;
}

void AdminController::sortAppointmentsByDateDesc(Appointment* arr, int n) {
    for (int i = 1; i < n; ++i) {
        Appointment key = arr[i]; int j = i - 1;
        while (j >= 0 && compareDates(arr[j].getDate(), key.getDate()) < 0)
        {
            arr[j + 1] = arr[j]; --j;
        }
        arr[j + 1] = key;
    }
}

void AdminController::addDoctor() {
    char name[51], spec[51], contact[12], pass[51];
    double fee;

    cout << "Enter doctor name (max 50 chars): ";
    cin.ignore();
    cin.getline(name, 51);
    if (!Validator::isValidName(name, 51)) { 
        cout << "Invalid name." << endl; 
        return;
    }

    cout << "Enter specialization (max 50 chars): ";
    cin.getline(spec, 51);
    if (!Validator::isValidName(spec, 51)) { 
        cout << "Invalid specialization." << endl; 
        return; 
    }

    cout << "Enter contact (11 digits): ";
    cin.getline(contact, 12);
    if (!Validator::isValidContact(contact)) { 
        cout << "Invalid contact." << endl; 
        return; 
    }

    cout << "Enter password (min 6 chars): ";
    cin.getline(pass, 51);
    if (!Validator::isValidPassword(pass)) { 
        cout << "Password too short." << endl; 
        return; 
    }

    cout << "Enter consultation fee: ";
    cin >> fee;
    if (!Validator::isPositiveFloat(fee)) { 
        cout << "Fee must be positive." << endl; 
        return;
    }

    int newId = doctors.maxId() + 1;
    Doctor d(newId, name, spec, contact, pass, fee);
    doctors.add(d);
    FileHandler::appendDoctor(d);
    cout << "Doctor added successfully. ID: " << newId << endl;
}

void AdminController::removeDoctor() {
    cout << "ID Name Specialization Fee" << endl;
    cout << "----------------------------------------------------" << endl;
    for (int i = 0; i < doctors.size(); ++i)
        cout << doctors.get(i).getId() << doctors.get(i).getName() << doctors.get(i).getSpecialization() << doctors.get(i).getFee() << endl;

    int docId;
    cout << "Enter Doctor ID to remove: ";
    cin >> docId;

    if (!doctors.findById(docId)) {
        cout << "Doctor not found." << endl;
        return; 
    }
    if (hasPendingAppointments(docId, false)) {
        cout << "Cannot remove doctor with pending appointments. Cancel or reassign them first." << endl;
        return;
    }
    doctors.removeById(docId);
    FileHandler::saveAllDoctors(doctors);
    cout << "Doctor removed." << endl;
}

void AdminController::addPatient() {
    char name[51], gender[3], contact[12], pass[51];
    int  age;
    double balance;

    cout << "Enter doctor name (max 50 chars): ";
    cin >> name;
    if (!Validator::isValidName(name, 51)) {
        cout << "Invalid name." << endl;
        return;
    }

    cout << "Enter age: ";
    cin >> age;
    if (!Validator::isValidAge(age)) {
        cout << "Invalid age." << endl;
        return;
    }

    cout << "Enter gender (M/F): ";
    cin >> gender;
    if (!Validator::isValidGender(gender)) { 
        cout << "Invalid gender." << endl;
        return; 
    }

    cout << "Enter contact (11 digits): ";
    cin >> contact;
    if (!Validator::isValidContact(contact)) {
        cout << "Invalid contact." << endl;
        return;
    }

    cout << "Enter password (min 6 chars): ";
    cin >> pass;
    if (!Validator::isValidPassword(pass)) {
        cout << "Password too short." << endl;
        return;
    }

    cout << "Enter initial balance: ";
    cin >> balance;
    if (!Validator::isPositiveFloat(balance)) { 
        cout << "Balance must be positive." << endl; 
        return; 
    }

    int newId = patients.maxId() + 1;
    Patient pt(newId, name, age, gender, contact, pass, balance);
    patients.add(pt);
    FileHandler::appendPatient(pt);
    cout << "Patient added successfully. ID: " << newId << endl;
}

void AdminController::removePatient() {
    cout << "ID Name Age Gender Contact Balance" << endl;
    cout << "--------------------------------------------------------------" << endl;
    for (int i = 0; i < patients.size(); ++i) {
        const Patient& p = patients.get(i);
        cout << p.getId() << " " << p.getName() << " " << p.getAge() << " " << p.getGender() << " " << p.getContact() << " " << p.getBalance() << endl;
    }

    int patId;
    cout << "Enter Patient ID to remove : ";
    cin >> patId;

    if (!patients.findById(patId)) { 
        cout << "Patient not found." << endl;
        return; 
    }
    if (hasPendingAppointments(patId, true)) {
        cout << "Cannot remove patient with pending appointments." << endl; 
        return;
    }
    if (hasUnpaidBills(patId)) {
        cout << "Cannot remove patient with unpaid bills." << endl; 
        return;
    }

    FileHandler::deletePatientCascade(patId, patients, appointments, bills, prescriptions);
    cout << "Patient removed successfully." << endl;
}

void AdminController::viewAllPatients() {
    cout << "ID Name Age Gender Contact Balance Unpaid Bills" << endl;
    cout << "--------------------------------------------------------------" << endl;
    for (int i = 0; i < patients.size(); ++i) {
        const Patient& p = patients.get(i);
        cout << p.getId() << " " << p.getName() << " " << p.getAge() << " " << p.getGender() << " " << p.getContact() << " " << p.getBalance() << " " << unpaidBillCount(p.getId()) << endl;
    }
}

void AdminController::viewAllDoctors() {
    cout << "ID Name Specialization Fee" << endl;
    cout << "----------------------------------------------------" << endl;
    for (int i = 0; i < doctors.size(); ++i)
        cout << doctors.get(i).getId() << doctors.get(i).getName() << doctors.get(i).getSpecialization() << doctors.get(i).getFee() << endl;
}

void AdminController::viewAllAppointments() {
    Appointment local[100]; int n = 0;
    for (int i = 0; i < appointments.size(); ++i) local[n++] = appointments.get(i);
    sortAppointmentsByDateDesc(local, n);

    cout << "ID Patient Doctor Date Slot Status" << endl;
    cout << "--------------------------------------------------------------------------" << endl;
    for (int i = 0; i < n; ++i) {
        Patient* p = patients.findById(local[i].getPatientId());
        Doctor* d = doctors.findById(local[i].getDoctorId());
        cout << local[i].getId();
        if (p) {
           cout << " " << p->getName();
        } 
        else {
            cout << " Unknown ";
        }
        if (d) {
            cout << " " << d->getName();
        }
        else {
            cout << " Unknown ";
        }
        cout << local[i].getDate() << " " << local[i].getTimeSlot() << " " << local[i].getStatus() << endl;
    }
}

void AdminController::viewUnpaidBills() {
    cout << endl << "Bill ID Patient Name Amount(PKR) Date" << endl;
    cout << "-----------------------------------------------------------" << endl;
    bool any = false;
    for (int i = 0; i < bills.size(); ++i) {
        const Bill& b = bills.get(i);
        if (!seq(b.getStatus(), "unpaid"))
            continue;
        Patient* p = patients.findById(b.getPatientId());
        double days = FileHandler::daysBetweenDateAndToday(b.getDate());
        bool overdue = days > 7.0;
        cout << b.getId();
        if (p) {
            cout << " " << p->getName();
        }
        else {
            cout << " Unknown ";
        }
        cout << b.getAmount() << " " << b.getDate();
        if (overdue) {
            cout << " [OVERDUE] " << endl;
        }
        else {
            cout << " " << endl;
        }
        any = true;
    }
    if (!any) 
        cout << "No unpaid bills." << endl;
}

void AdminController::dischargePatient() {
    int patId;
    cout << "Enter Patient ID: ";
    cin >> patId;

    if (!patients.findById(patId)) { 
        cout << "Patient not found." << endl; 
        return;
    }
    if (hasUnpaidBills(patId)) {
        cout << "Cannot discharge patient with unpaid bills." << endl; 
        return;
    }
    if (hasPendingAppointments(patId, true)) {
        cout << "Cannot discharge patient with pending appointments." << endl; 
        return;
    }

    FileHandler::archivePatient(patId, patients, appointments, bills, prescriptions);
    FileHandler::deletePatientCascade(patId, patients, appointments, bills, prescriptions);
    cout << "Patient discharged and archived successfully." << endl;
}

void AdminController::viewSecurityLog() {
    FileHandler::displaySecurityLog();
}

void AdminController::generateDailyReport() {
    char today[11]; FileHandler::getTodayDate(today);
    cout << endl << "=== Daily Report for " << today << " ===" << endl;

    int total = 0, pending = 0, completed = 0, noshow = 0, cancelled = 0;
    for (int i = 0; i < appointments.size(); ++i) {
        const Appointment& a = appointments.get(i);
        if (!seq(a.getDate(), today))
            continue;
        ++total;
        if (seq(a.getStatus(), "pending"))   
            ++pending;
        else if (seq(a.getStatus(), "completed"))
            ++completed;
        else if (seq(a.getStatus(), "no_show"))  
            ++noshow;
        else if (seq(a.getStatus(), "cancelled")) 
            ++cancelled;
    }
    cout << "Total appointments today: " << total << " (Pending: " << pending << " Completed : " << completed << " No - show : " << noshow << " Cancelled : " << cancelled << endl; 

    double revenue = 0;
    for (int i = 0; i < bills.size(); ++i) {
        const Bill& b = bills.get(i);
        if (seq(b.getDate(), today) && seq(b.getStatus(), "paid"))
            revenue += b.getAmount();
    }
    cout << "Revenue collected today (paid bills): PKR " << revenue << endl;

    cout << endl << "Patients with outstanding unpaid bills : " << endl;
    cout << "Patient Name Total Owed" << endl;
    cout << "------------------------------------" << endl;
    bool anyUnpaid = false;
    for (int i = 0; i < patients.size(); ++i) {
        const Patient& pt = patients.get(i);
        double owed = 0;
        for (int j = 0; j < bills.size(); ++j) {
            const Bill& b = bills.get(j);
            if (b.getPatientId() == pt.getId() && seq(b.getStatus(), "unpaid"))
                owed += b.getAmount();
        }
        if (owed > 0) {
            cout << pt.getName() << " " << owed << endl;
            anyUnpaid = true;
        }
    }
    if (!anyUnpaid) 
        cout << "None." << endl;

    cout << "Doctor - wise summary for today:" << endl;
    cout << "Doctor Name Completed Pending No-show" << endl;
    cout << "--------------------------------------------------" << endl;
    for (int i = 0; i < doctors.size(); ++i) {
        const Doctor& d = doctors.get(i);
        int dc = 0, dp = 0, dn = 0;
        for (int j = 0; j < appointments.size(); ++j) {
            const Appointment& a = appointments.get(j);
            if (a.getDoctorId() != d.getId() || !seq(a.getDate(), today)) 
                continue;
            if (seq(a.getStatus(), "completed"))
                ++dc;
            else if (seq(a.getStatus(), "pending"))   
                ++dp;
            else if (seq(a.getStatus(), "no_show"))  
                ++dn;
        }
        if (dc || dp || dn)
            cout << d.getName() << " " << dc << " " << dp << " " << dn << endl;
    }
}

void AdminController::run() {
    int choice;
    do {
        cout << endl << "Admin Panel -- MediCore" << endl;
        cout << "======================" << endl;
        cout << " 1. Add Doctor" << endl;
        cout << " 2. Remove Doctor" << endl;
        cout << " 3. Add Patient" << endl;
        cout << " 4. Remove Patient" << endl;
        cout << " 5. View All Patients" << endl;
        cout << " 6. View All Doctors" << endl;
        cout << " 7. View All Appointments" << endl;
        cout << " 8. View Unpaid Bills" << endl;
        cout << " 9. Discharge Patient" << endl;
        cout << "10. View Security Log" << endl;
        cout << "11. Generate Daily Report" << endl;
        cout << "12. Logout" << endl;
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1) {
            addDoctor();
        }
        else if (choice == 2) {
            removeDoctor();
        }
        else if (choice == 3) {
            addPatient();
        }
        else if (choice == 4) {
            removePatient();
        }
        else if (choice == 5) {
            viewAllPatients();
        }
        else if (choice == 6) {
            viewAllDoctors();
        }
        else if (choice == 7) {
            viewAllAppointments();
        }
        else if (choice == 8) {
            viewUnpaidBills();
        }
        else if (choice == 9) {
            dischargePatient();
        }
        else if (choice == 10) {
            viewSecurityLog();
        }
        else if (choice == 11) {
            generateDailyReport();
        }
        else if (choice == 12) {
            cout << "Logging out..." << endl;
            break;
        }
        else {
            cout << "Invalid choice." << endl;
        }
    } while (1);
}