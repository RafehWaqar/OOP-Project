#include "FileHandler.h"
#include "HospitalException.h"
#include <fstream>
#include <iostream>
#include <ctime>
#include <cstring>
using namespace std;

void FileHandler::getTodayDate(char* buf) {
    time_t t = time(nullptr);
    tm lt;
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
    buf[10] = '\0';
}

int FileHandler::getCurrentYear() {
    time_t t = time(nullptr);
    tm lt;
    localtime_s(&lt, &t);
    return lt.tm_year + 1900;
}

double FileHandler::daysBetweenDateAndToday(const char* date) {
    int d1 = (date[0] - '0') * 10 + (date[1] - '0');
    int m1 = (date[3] - '0') * 10 + (date[4] - '0');
    int yr1 = (date[6] - '0') * 1000 + (date[7] - '0') * 100 + (date[8] - '0') * 10 + (date[9] - '0');
    char today[11];
    getTodayDate(today);
    int d2 = (today[0] - '0') * 10 + (today[1] - '0');
    int m2 = (today[3] - '0') * 10 + (today[4] - '0');
    int yr2 = (today[6] - '0') * 1000 + (today[7] - '0') * 100
        + (today[8] - '0') * 10 + (today[9] - '0');

    auto toDays = [](int y, int m, int d) -> long {
        if (m < 3) { y--; m += 12; }
        long era = (y >= 0 ? y : y - 399) / 400;
        int  yoe = (int)(y - era * 400);
        int  doy = (153 * (m - 3) + 2) / 5 + d - 1;
        int  doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
        return era * 146097 + doe;
        };

    long days1 = toDays(yr1, m1, d1);
    long days2 = toDays(yr2, m2, d2);
    return (double)(days2 - days1);
}


void FileHandler::loadPatients(Storage<Patient>& store) {
    std::ifstream in("patients.txt");
    if (!in.is_open()) throw FileNotFoundException("patients.txt");

    char sid[16], name[51], sage[8], gender[3], contact[13], pass[51], sbal[20];

    while (in.getline(sid, 16, ',')) {
        in.getline(name, 51, ',');
        in.getline(sage, 8, ',');
        in.getline(gender, 3, ',');
        in.getline(contact, 13, ',');
        in.getline(pass, 51, ',');
        in.getline(sbal, 20, '\n');

        int i = 0; while (sbal[i] && sbal[i] != '\r') ++i; sbal[i] = '\0';

        int id = 0;
        for (int k = 0; sid[k] >= '0' && sid[k] <= '9'; ++k) id = id * 10 + (sid[k] - '0');
        int age = 0;
        for (int k = 0; sage[k] >= '0' && sage[k] <= '9'; ++k) age = age * 10 + (sage[k] - '0');

        double bal = 0; int j = 0;
        for (; sbal[j] >= '0' && sbal[j] <= '9'; ++j) bal = bal * 10 + (sbal[j] - '0');
        if (sbal[j] == '.') {
            ++j; double f = 0.1;
            for (; sbal[j] >= '0' && sbal[j] <= '9'; ++j, f *= 0.1) bal += (sbal[j] - '0') * f;
        }

        store.add(Patient(id, name, age, gender, contact, pass, bal));
    }
    in.close();
}

void FileHandler::loadDoctors(Storage<Doctor>& store) {
    std::ifstream in("doctors.txt");
    if (!in.is_open()) throw FileNotFoundException("doctors.txt");

    char sid[16], name[51], spec[51], contact[13], pass[51], sfee[20];

    while (in.getline(sid, 16, ',')) {
        in.getline(name, 51, ',');
        in.getline(spec, 51, ',');
        in.getline(contact, 13, ',');
        in.getline(pass, 51, ',');
        in.getline(sfee, 20, '\n');

        int i = 0; while (sfee[i] && sfee[i] != '\r') ++i; sfee[i] = '\0';

        int id = 0;
        for (int k = 0; sid[k] >= '0' && sid[k] <= '9'; ++k) id = id * 10 + (sid[k] - '0');

        double fee = 0; int j = 0;
        for (; sfee[j] >= '0' && sfee[j] <= '9'; ++j) fee = fee * 10 + (sfee[j] - '0');
        if (sfee[j] == '.') {
            ++j; double f = 0.1;
            for (; sfee[j] >= '0' && sfee[j] <= '9'; ++j, f *= 0.1) fee += (sfee[j] - '0') * f;
        }

        store.add(Doctor(id, name, spec, contact, pass, fee));
    }
    in.close();
}

void FileHandler::loadAdmin(Admin& admin) {
    std::ifstream in("admin.txt");
    if (!in.is_open()) throw FileNotFoundException("admin.txt");

    char sid[16], name[51], pass[51];

    if (in.getline(sid, 16, ',')) {
        in.getline(name, 51, ',');
        in.getline(pass, 51, '\n');

        int i = 0; while (pass[i] && pass[i] != '\r') ++i; pass[i] = '\0';

        int id = 0;
        for (int k = 0; sid[k] >= '0' && sid[k] <= '9'; ++k) id = id * 10 + (sid[k] - '0');

        admin = Admin(id, name, pass);
    }
    in.close();
}

void FileHandler::loadAppointments(Storage<Appointment>& store) {
    std::ifstream in("appointments.txt");
    if (!in.is_open()) throw FileNotFoundException("appointments.txt");

    char sid[16], spid[16], sdid[16], date[11], slot[7], status[12];

    while (in.getline(sid, 16, ',')) {
        in.getline(spid, 16, ',');
        in.getline(sdid, 16, ',');
        in.getline(date, 11, ',');
        in.getline(slot, 7, ',');
        in.getline(status, 12, '\n');

        int i = 0; while (status[i] && status[i] != '\r') ++i; status[i] = '\0';

        int id = 0, pid = 0, did = 0;
        for (int k = 0; sid[k] >= '0' && sid[k] <= '9'; ++k) id = id * 10 + (sid[k] - '0');
        for (int k = 0; spid[k] >= '0' && spid[k] <= '9'; ++k) pid = pid * 10 + (spid[k] - '0');
        for (int k = 0; sdid[k] >= '0' && sdid[k] <= '9'; ++k) did = did * 10 + (sdid[k] - '0');

        store.add(Appointment(id, pid, did, date, slot, status));
    }
    in.close();
}

void FileHandler::loadBills(Storage<Bill>& store) {
    std::ifstream in("bills.txt");
    if (!in.is_open()) throw FileNotFoundException("bills.txt");

    char sid[16], spid[16], said[16], samt[20], status[12], date[11];

    while (in.getline(sid, 16, ',')) {
        in.getline(spid, 16, ',');
        in.getline(said, 16, ',');
        in.getline(samt, 20, ',');
        in.getline(status, 12, ',');
        in.getline(date, 11, '\n');

        int i = 0; while (date[i] && date[i] != '\r') ++i; date[i] = '\0';

        int id = 0, pid = 0, aid = 0;
        for (int k = 0; sid[k] >= '0' && sid[k] <= '9'; ++k) id = id * 10 + (sid[k] - '0');
        for (int k = 0; spid[k] >= '0' && spid[k] <= '9'; ++k) pid = pid * 10 + (spid[k] - '0');
        for (int k = 0; said[k] >= '0' && said[k] <= '9'; ++k) aid = aid * 10 + (said[k] - '0');

        double amt = 0; int j = 0;
        for (; samt[j] >= '0' && samt[j] <= '9'; ++j) amt = amt * 10 + (samt[j] - '0');
        if (samt[j] == '.') {
            ++j; double f = 0.1;
            for (; samt[j] >= '0' && samt[j] <= '9'; ++j, f *= 0.1) amt += (samt[j] - '0') * f;
        }

        store.add(Bill(id, pid, aid, amt, status, date));
    }
    in.close();
}

void FileHandler::loadPrescriptions(Storage<Prescription>& store) {
    std::ifstream in("prescriptions.txt");
    if (!in.is_open()) throw FileNotFoundException("prescriptions.txt");

    char sid[16], said[16], spid[16], sdid[16], date[11], meds[501], notes[301];

    while (in.getline(sid, 16, ',')) {
        in.getline(said, 16, ',');
        in.getline(spid, 16, ',');
        in.getline(sdid, 16, ',');
        in.getline(date, 11, ',');
        in.getline(meds, 501, ',');
        in.getline(notes, 301, '\n');

        int i = 0; while (notes[i] && notes[i] != '\r') ++i; notes[i] = '\0';

        int id = 0, aid = 0, pid = 0, did = 0;
        for (int k = 0; sid[k] >= '0' && sid[k] <= '9'; ++k) id = id * 10 + (sid[k] - '0');
        for (int k = 0; said[k] >= '0' && said[k] <= '9'; ++k) aid = aid * 10 + (said[k] - '0');
        for (int k = 0; spid[k] >= '0' && spid[k] <= '9'; ++k) pid = pid * 10 + (spid[k] - '0');
        for (int k = 0; sdid[k] >= '0' && sdid[k] <= '9'; ++k) did = did * 10 + (sdid[k] - '0');

        store.add(Prescription(id, aid, pid, did, date, meds, notes));
    }
    in.close();
}


void FileHandler::appendPatient(const Patient& pt) {
    std::ofstream out("patients.txt", std::ios::app);
    if (!out.is_open()) throw FileNotFoundException("patients.txt");
    out << pt.getId() << ','
        << pt.getName() << ','
        << pt.getAge() << ','
        << pt.getGender() << ','
        << pt.getContact() << ','
        << pt.getPassword() << ',';
    out.precision(2); out << std::fixed << pt.getBalance() << '\n';
    out.close();
}

void FileHandler::appendDoctor(const Doctor& d) {
    std::ofstream out("doctors.txt", std::ios::app);
    if (!out.is_open()) throw FileNotFoundException("doctors.txt");
    out << d.getId() << ','
        << d.getName() << ','
        << d.getSpecialization() << ','
        << d.getContact() << ','
        << d.getPassword() << ',';
    out.precision(2); out << std::fixed << d.getFee() << '\n';
    out.close();
}

void FileHandler::appendAppointment(const Appointment& a) {
    std::ofstream out("appointments.txt", std::ios::app);
    if (!out.is_open()) throw FileNotFoundException("appointments.txt");
    out << a.getId() << ','
        << a.getPatientId() << ','
        << a.getDoctorId() << ','
        << a.getDate() << ','
        << a.getTimeSlot() << ','
        << a.getStatus() << '\n';
    out.close();
}

void FileHandler::appendBill(const Bill& b) {
    std::ofstream out("bills.txt", std::ios::app);
    if (!out.is_open()) throw FileNotFoundException("bills.txt");
    out << b.getId() << ','
        << b.getPatientId() << ','
        << b.getAppointmentId() << ',';
    out.precision(2); out << std::fixed << b.getAmount() << ','
        << b.getStatus() << ','
        << b.getDate() << '\n';
    out.close();
}

void FileHandler::appendPrescription(const Prescription& pr) {
    std::ofstream out("prescriptions.txt", std::ios::app);
    if (!out.is_open()) throw FileNotFoundException("prescriptions.txt");
    out << pr.getId() << ','
        << pr.getAppointmentId() << ','
        << pr.getPatientId() << ','
        << pr.getDoctorId() << ','
        << pr.getDate() << ','
        << pr.getMedicines() << ','
        << pr.getNotes() << '\n';
    out.close();
}


void FileHandler::saveAllPatients(const Storage<Patient>& store) {
    std::ofstream out("patients.txt", std::ios::trunc);
    if (!out.is_open()) throw FileNotFoundException("patients.txt");
    out.precision(2); out << std::fixed;
    for (int i = 0; i < store.size(); ++i) {
        const Patient& pt = store.get(i);
        out << pt.getId() << ','
            << pt.getName() << ','
            << pt.getAge() << ','
            << pt.getGender() << ','
            << pt.getContact() << ','
            << pt.getPassword() << ','
            << pt.getBalance() << '\n';
    }
    out.close();
}

void FileHandler::saveAllDoctors(const Storage<Doctor>& store) {
    std::ofstream out("doctors.txt", std::ios::trunc);
    if (!out.is_open()) throw FileNotFoundException("doctors.txt");
    out.precision(2); out << std::fixed;
    for (int i = 0; i < store.size(); ++i) {
        const Doctor& d = store.get(i);
        out << d.getId() << ','
            << d.getName() << ','
            << d.getSpecialization() << ','
            << d.getContact() << ','
            << d.getPassword() << ','
            << d.getFee() << '\n';
    }
    out.close();
}

void FileHandler::saveAllAppointments(const Storage<Appointment>& store) {
    std::ofstream out("appointments.txt", std::ios::trunc);
    if (!out.is_open()) throw FileNotFoundException("appointments.txt");
    for (int i = 0; i < store.size(); ++i) {
        const Appointment& a = store.get(i);
        out << a.getId() << ','
            << a.getPatientId() << ','
            << a.getDoctorId() << ','
            << a.getDate() << ','
            << a.getTimeSlot() << ','
            << a.getStatus() << '\n';
    }
    out.close();
}

void FileHandler::saveAllBills(const Storage<Bill>& store) {
    std::ofstream out("bills.txt", std::ios::trunc);
    if (!out.is_open()) throw FileNotFoundException("bills.txt");
    out.precision(2); out << std::fixed;
    for (int i = 0; i < store.size(); ++i) {
        const Bill& b = store.get(i);
        out << b.getId() << ','
            << b.getPatientId() << ','
            << b.getAppointmentId() << ','
            << b.getAmount() << ','
            << b.getStatus() << ','
            << b.getDate() << '\n';
    }
    out.close();
}

void FileHandler::saveAllPrescriptions(const Storage<Prescription>& store) {
    std::ofstream out("prescriptions.txt", std::ios::trunc);
    if (!out.is_open()) throw FileNotFoundException("prescriptions.txt");
    for (int i = 0; i < store.size(); ++i) {
        const Prescription& pr = store.get(i);
        out << pr.getId() << ','
            << pr.getAppointmentId() << ','
            << pr.getPatientId() << ','
            << pr.getDoctorId() << ','
            << pr.getDate() << ','
            << pr.getMedicines() << ','
            << pr.getNotes() << '\n';
    }
    out.close();
}


void FileHandler::deletePatientCascade(int patientId,
    Storage<Patient>& patients,
    Storage<Appointment>& appts,
    Storage<Bill>& bills,
    Storage<Prescription>& prescriptions) {
    patients.removeById(patientId);

    for (int i = appts.size() - 1; i >= 0; --i)
        if (appts.get(i).getPatientId() == patientId)
            appts.removeById(appts.get(i).getId());

    for (int i = bills.size() - 1; i >= 0; --i)
        if (bills.get(i).getPatientId() == patientId)
            bills.removeById(bills.get(i).getId());

    for (int i = prescriptions.size() - 1; i >= 0; --i)
        if (prescriptions.get(i).getPatientId() == patientId)
            prescriptions.removeById(prescriptions.get(i).getId());

    saveAllPatients(patients);
    saveAllAppointments(appts);
    saveAllBills(bills);
    saveAllPrescriptions(prescriptions);
}



void FileHandler::archivePatient(int patientId,
    const Storage<Patient>& patients,
    const Storage<Appointment>& appts,
    const Storage<Bill>& bills,
    const Storage<Prescription>& prescriptions) {
    std::ofstream out("discharged.txt", std::ios::app);
    if (!out.is_open()) throw FileNotFoundException("discharged.txt");
    out.precision(2); out << std::fixed;

    const Patient* pt = patients.findById(patientId);
    if (pt) {
        out << "PATIENT,"
            << pt->getId() << ','
            << pt->getName() << ','
            << pt->getAge() << ','
            << pt->getGender() << ','
            << pt->getContact() << ','
            << pt->getPassword() << ','
            << pt->getBalance() << '\n';
    }

    for (int i = 0; i < appts.size(); ++i) {
        const Appointment& a = appts.get(i);
        if (a.getPatientId() != patientId) continue;
        out << "APPOINTMENT,"
            << a.getId() << ','
            << a.getPatientId() << ','
            << a.getDoctorId() << ','
            << a.getDate() << ','
            << a.getTimeSlot() << ','
            << a.getStatus() << '\n';
    }

    for (int i = 0; i < bills.size(); ++i) {
        const Bill& b = bills.get(i);
        if (b.getPatientId() != patientId) continue;
        out << "BILL,"
            << b.getId() << ','
            << b.getPatientId() << ','
            << b.getAppointmentId() << ','
            << b.getAmount() << ','
            << b.getStatus() << ','
            << b.getDate() << '\n';
    }

    for (int i = 0; i < prescriptions.size(); ++i) {
        const Prescription& pr = prescriptions.get(i);
        if (pr.getPatientId() != patientId) continue;
        out << "PRESCRIPTION,"
            << pr.getId() << ','
            << pr.getAppointmentId() << ','
            << pr.getPatientId() << ','
            << pr.getDoctorId() << ','
            << pr.getDate() << ','
            << pr.getMedicines() << ','
            << pr.getNotes() << '\n';
    }
    out.close();
}


void FileHandler::logSecurityEvent(const char* timestamp, const char* role,
    const char* enteredId, const char* result) {
    std::ofstream out("security_log.txt", std::ios::app);
    if (!out.is_open()) return;
    out << timestamp << ','
        << role << ','
        << enteredId << ','
        << result << '\n';
    out.close();
}

void FileHandler::displaySecurityLog() {
    std::ifstream in("security_log.txt");
    if (!in.is_open()) { 
        cout << "No security events logged.\n"; 
        return; 
    }

    char line[256];
    bool empty = true;
    while (in.getline(line, 256)) {
        if (line[0] == '\0' || line[0] == '\r') continue;
        cout << line << '\n';
        empty = false;
    }
    if (empty) cout << "No security events logged.\n";
    in.close();
}