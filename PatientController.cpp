#include "PatientController.h"
#include <cstdio>
#include <ctime>
#include <iomanip>
#include <iostream>
using namespace std;

PatientController::PatientController(Patient& p,
    Storage<Patient>& pts,
    Storage<Doctor>& docs,
    Storage<Appointment>& appts,
    Storage<Bill>& bls,
    Storage<Prescription>& prescs)
    : currentPatient(p), patients(pts), doctors(docs),
    appointments(appts), bills(bls), prescriptions(prescs) {
}


static bool seq(const char* a, const char* b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') { if (a[i] != b[i]) return false; ++i; }
    return a[i] == b[i];
}

int PatientController::compareDates(const char* a, const char* b) {
    auto getField = [](const char* s, int pos, int len) -> int {
        int v = 0;
        for (int i = 0; i < len; ++i) v = v * 10 + (s[pos + i] - '0');
        return v;
        };
    int ay = getField(a, 6, 4), am = getField(a, 3, 2), ad = getField(a, 0, 2);
    int by = getField(b, 6, 4), bm = getField(b, 3, 2), bd = getField(b, 0, 2);
    if (ay != by) return ay < by ? -1 : 1;
    if (am != bm) return am < bm ? -1 : 1;
    if (ad != bd) return ad < bd ? -1 : 1;
    return 0;
}

void PatientController::sortAppointmentsByDateAsc(Appointment* arr, int n) {
    for (int i = 1; i < n; ++i) {
        Appointment key = arr[i];
        int j = i - 1;
        while (j >= 0 && compareDates(arr[j].getDate(), key.getDate()) > 0) {
            arr[j + 1] = arr[j]; --j;
        }
        arr[j + 1] = key;
    }
}

void PatientController::sortPrescriptionsByDateDesc(Prescription* arr, int n) {
    for (int i = 1; i < n; ++i) {
        Prescription key = arr[i];
        int j = i - 1;
        while (j >= 0 && compareDates(arr[j].getDate(), key.getDate()) < 0) {
            arr[j + 1] = arr[j]; --j;
        }
        arr[j + 1] = key;
    }
}

bool PatientController::slotTaken(int doctorId, const char* date, const char* slot) {
    for (int i = 0; i < appointments.size(); ++i) {
        const Appointment& a = appointments.get(i);
        if (a.getDoctorId() == doctorId &&
            seq(a.getDate(), date) &&
            seq(a.getTimeSlot(), slot) &&
            !seq(a.getStatus(), "cancelled"))
            return true;
    }
    return false;
}

void PatientController::displayAvailableSlots(int doctorId, const char* date) {
    const char* slots[] = { "09:00","10:00","11:00","12:00",
                           "13:00","14:00","15:00","16:00" };
    cout << endl << "Available slots on " << date << endl;
    bool anyFree = false;
    for (int i = 0; i < 8; ++i) {
        if (!slotTaken(doctorId, date, slots[i])) {
            cout << " " << slots[i] << endl;
            anyFree = true;
        }
    }
    if (!anyFree) 
        cout << " No slots available." << endl;
}

void PatientController::buildTimestamp(char* buf) {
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

void PatientController::bookAppointment() {
    char spec[51];
    cout << "Enter specialization to search (e.g. Cardiology): ";
    cin >> spec;
    Doctor* matched[100]; int mc = 0;
    for (int i = 0; i < doctors.size(); ++i) {
        if (Validator::iequal(doctors.get(i).getSpecialization(), spec))
            matched[mc++] = &doctors.get(i);
    }
    if (mc == 0) {
        cout << "No doctors available for that specialization." << endl;
        return;
    }
    cout << "ID Name Specialization Fee" << endl;
    cout << "--------------------------------------------------------" << endl;
    for (int i = 0; i < mc; ++i)
        cout << matched[i]->getId() << matched[i]->getName() << matched[i]->getSpecialization() << matched[i]->getFee();

    int docId;
    cout << "Enter Doctor ID: ";
    cin >> docId;
    Doctor* chosenDoc = doctors.findById(docId);
    if (!chosenDoc) {
        cout << "Doctor not found." << endl;
        return;
    }

    char date[11];
    int yr = FileHandler::getCurrentYear();
    int attempts = 0;
    bool validDate = false;
    while (attempts < 3) {
        cout << "Enter date (DD-MM-YYYY): ";
        cin >> date;
        if (Validator::isValidDate(date, yr)) { 
            validDate = true; 
            break; 
        }
        cout << "Invalid date. Use format DD-MM-YYYY." << endl;
        ++attempts;
    }
    if (!validDate) 
        return;

    displayAvailableSlots(docId, date);
    char slot[7];
    while (true) {
        cout << "Enter time slot (e.g. 09:00): ";
        cin >> slot;
        if (!Validator::isValidTimeSlot(slot)) {
            cout << "Invalid time slot." << endl; 
            continue;
        }
        if (slotTaken(docId, date, slot)) {
            try {
                throw SlotUnavailableException(); 
            }
            catch (SlotUnavailableException& e) {
                cout << e.what() << endl;
                displayAvailableSlots(docId, date);
            }
        }
        else 
            break;
    }

    if (currentPatient.getBalance() < chosenDoc->getFee()) {
        try { 
            throw InsufficientFundsException(); 
        }
        catch (InsufficientFundsException& e) { 
            cout << e.what() << endl;
            return; 
        }
    }

    int newApptId = appointments.maxId() + 1;
    Appointment appt(newApptId, currentPatient.getId(), docId, date, slot, "pending");
    appointments.add(appt);
    FileHandler::appendAppointment(appt);

    currentPatient -= chosenDoc->getFee();
    Patient* stored = patients.findById(currentPatient.getId());
    if (stored) stored->setBalance(currentPatient.getBalance());
    FileHandler::saveAllPatients(patients);

    int newBillId = bills.maxId() + 1;
    Bill bill(newBillId, currentPatient.getId(), newApptId,
        chosenDoc->getFee(), "unpaid", date);
    bills.add(bill);
    FileHandler::appendBill(bill);

    cout << "Appointment booked successfully. Appointment ID: " << newApptId << endl;
}

void PatientController::cancelAppointment() {
    Appointment* pending[100]; int pc = 0;
    for (int i = 0; i < appointments.size(); ++i) {
        Appointment& a = appointments.get(i);
        if (a.getPatientId() == currentPatient.getId() && seq(a.getStatus(), "pending"))
            pending[pc++] = &a;
    }
    if (pc == 0) { 
        cout << "You have no pending appointments." <<endl;
        return; 
    }

    cout << "Appt ID Doctor Name Date Time Slot" << endl;
    cout << "-----------------------------------------------------" << endl;
    for (int i = 0; i < pc; ++i) {
        Doctor* d = doctors.findById(pending[i]->getDoctorId());
        cout << pending[i]->getId();
        if (d) {
            cout << " " << d->getName();
        }
        else {
            cout << " Unknown ";
        }
        cout << pending[i]->getDate() << " " << pending[i]->getTimeSlot();
    }

    int apptId;
    cout << "Enter Appointment ID to cancel: ";
    cin >> apptId;

    Appointment* target = nullptr;
    for (int i = 0; i < pc; ++i)
        if (pending[i]->getId() == apptId) { target = pending[i]; break; }
    if (!target) {
        cout << "Invalid appointment ID." << endl;
        return; 
    }

    double refund = 0;
    for (int i = 0; i < bills.size(); ++i) {
        Bill& b = bills.get(i);
        if (b.getAppointmentId() == apptId && b.getPatientId() == currentPatient.getId()) {
            refund = b.getAmount();
            b.setStatus("cancelled");
        }
    }
    FileHandler::saveAllBills(bills);

    target->setStatus("cancelled");
    FileHandler::saveAllAppointments(appointments);

    currentPatient += refund;
    Patient* stored = patients.findById(currentPatient.getId());
    if (stored) stored->setBalance(currentPatient.getBalance());
    FileHandler::saveAllPatients(patients);

    cout << "Appointment cancelled. PKR " << refund << " refunded to your balance." << endl;
}

void PatientController::viewAppointments() {
    Appointment local[100]; int n = 0;
    for (int i = 0; i < appointments.size(); ++i)
        if (appointments.get(i).getPatientId() == currentPatient.getId())
            local[n++] = appointments.get(i);
    if (n == 0) {
        cout << "No appointments found." << endl;
        return; 
    }

    sortAppointmentsByDateAsc(local, n);
    cout << "ID Doctor Specialization Date Slot Status" << endl;
    cout << "------------------------------------------------------------------------" << endl;
    for (int i = 0; i < n; ++i) {
        Doctor* d = doctors.findById(local[i].getDoctorId());
        cout << local[i].getId();
        if (d) {
            cout << " " << d->getName() << " " << d->getSpecialization() << " ";
        } 
        else {
            cout << " Unknown N/A " ;
        }
        cout << local[i].getDate() << " " << local[i].getTimeSlot() << " " << local[i].getStatus() << endl;
    }
}

void PatientController::viewMedicalRecords() {
    Prescription local[100]; int n = 0;
    for (int i = 0; i < prescriptions.size(); ++i)
        if (prescriptions.get(i).getPatientId() == currentPatient.getId())
            local[n++] = prescriptions.get(i);
    if (n == 0) { 
        cout << "No medical records found." << endl; 
        return; 
    }

    sortPrescriptionsByDateDesc(local, n);
    cout << "Date Doctor Medicines Notes" << endl;
    cout << endl << "------------------------------------------------------------------------ - " << endl;
    for (int i = 0; i < n; ++i) {
        Doctor* d = doctors.findById(local[i].getDoctorId());
        cout << local[i].getDate();
        if (d) {
            cout << " " << d->getName() << " ";
        }
        else {
            cout << "Unknown ";
        }
        cout << local[i].getMedicines() <<  " " << local[i].getNotes() << endl;
    }
}

void PatientController::viewBills() {
    double totalUnpaid = 0;
    bool found = false;
    cout << "Bill ID Appt ID Amount(PKR) Status Date" << endl;
    cout << endl << "-----------------------------------------------------------" << endl;
    for (int i = 0; i < bills.size(); ++i) {
        const Bill& b = bills.get(i);
        if (b.getPatientId() != currentPatient.getId()) continue;
        cout << b.getId() << " " << b.getAppointmentId() << " " << b.getAmount() << " " << b.getStatus() << " " << b.getDate() << endl;
        if (seq(b.getStatus(), "unpaid")) totalUnpaid += b.getAmount();
        found = true;
    }
    if (!found) { 
        cout << "No bills found." << endl; 
        return; 
    }
    cout << "Total outstanding: PKR" << totalUnpaid << endl;
}

void PatientController::payBill() {
    bool anyUnpaid = false;
    cout << endl << "Bill ID Amount(PKR) Status Date";
    cout << "----------------------------------------------" << endl;
    for (int i = 0; i < bills.size(); ++i) {
        const Bill& b = bills.get(i);
        if (b.getPatientId() == currentPatient.getId() && seq(b.getStatus(), "unpaid")) {
            cout << " " << b.getId() << " " << b.getAmount() << " " << b.getStatus() << " " << b.getDate() << endl;
            anyUnpaid = true;
        }
    }
    if (!anyUnpaid) {
        cout << "No unpaid bills." << endl; 
        return; 
    }

    int billId;
    cout << "Enter Bill ID to pay: ";
    cin >> billId;

    Bill* target = nullptr;
    for (int i = 0; i < bills.size(); ++i) {
        Bill& b = bills.get(i);
        if (b.getId() == billId && b.getPatientId() == currentPatient.getId()
            && seq(b.getStatus(), "unpaid")) {
            target = &b; 
            break;
        }
    }
    if (!target) { 
        cout << "Invalid bill ID." << endl; 
        return; 
    }

    if (currentPatient.getBalance() < target->getAmount()) {
        try { throw InsufficientFundsException(); }
        catch (InsufficientFundsException& e) { 
            cout << e.what(); 
            return; 
        }
    }

    currentPatient -= target->getAmount();
    target->setStatus("paid");
    FileHandler::saveAllBills(bills);

    Patient* stored = patients.findById(currentPatient.getId());
    if (stored) 
        stored->setBalance(currentPatient.getBalance());
    FileHandler::saveAllPatients(patients);

    cout << "Bill paid successfully.Remaining balance : PKR " << currentPatient.getBalance() << endl;
}

void PatientController::topUpBalance() {
    int attempts = 0;
    while (attempts < 3) {
        double amount;
        cout << "Enter amount to add (PKR): ";
        cin >> amount;
        if (!Validator::isPositiveFloat(amount)) {
            try { throw InvalidInputException("Amount must be a positive number."); }
            catch (InvalidInputException& e) { 
                cout << e.what() << endl; 
                ++attempts; 
                continue; 
            }
        }
        currentPatient += amount;
        Patient* stored = patients.findById(currentPatient.getId());
        if (stored) 
            stored->setBalance(currentPatient.getBalance());
        FileHandler::saveAllPatients(patients);
        cout << "Balance updated. New balance: PKR " << currentPatient.getBalance() << endl;
        return;
    }
    cout << "Too many invalid attempts. Returning to menu." << endl;
}
void PatientController::run() {
    int choice;
    do {
        cout << endl << "Welcome, " << currentPatient.getName() << endl;
        cout << "Balance: PKR " << currentPatient.getBalance() << endl;
        cout << "========================" << endl;
        cout << "1. Book Appointment" << endl;
        cout << "2. Cancel Appointment" << endl;
        cout << "3. View My Appointments" << endl;
        cout << "4. View My Medical Records" << endl;
        cout << "5. View My Bills" << endl;
        cout << "6. Pay Bill" << endl;
        cout << "7. Top Up Balance" << endl;
        cout << "8. Logout" << endl;
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1) { 
            bookAppointment(); 
        }
        else if (choice == 2) {
            cancelAppointment();
        }
        else if (choice == 3) {
            viewAppointments();
        }
        else if (choice == 4) {
            viewMedicalRecords();
        }
        else if (choice == 5) {
            viewBills();
        }
        else if (choice == 6) {
            payBill();
        }
        else if (choice == 7) {
            topUpBalance();
        }
        else if (choice == 8) {
            cout << "Logging out...." << endl;
            break;
        }
        else {
            cout << "Invalid choice." << endl;
        }
    } while (1);
}