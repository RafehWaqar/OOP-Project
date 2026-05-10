#ifndef HOSPITAL_EXCEPTION_H
#define HOSPITAL_EXCEPTION_H

class HospitalException {
protected:
    char message[200];

    static void cpStr(char* dst, const char* src, int maxLen) {
        int i = 0;
        while (i < maxLen - 1 && src[i] != '\0') { dst[i] = src[i]; ++i; }
        dst[i] = '\0';
    }

public:
    HospitalException() {
        message[0] = '\0'; 
    }
    explicit HospitalException(const char* msg) { cpStr(message, msg, 200); }
    virtual ~HospitalException() {}
    virtual const char* what() const { 
        return message; 
    }
};


class FileNotFoundException : public HospitalException {
public:
    explicit FileNotFoundException(const char* filename) {

        const char* prefix = "File not found: ";
        int i = 0;
        while (i < 199 && prefix[i] != '\0') {
            message[i] = prefix[i]; ++i; 
        }
        int j = 0;
        while (i < 199 && filename[j] != '\0') { 
            message[i++] = filename[j++]; 
        }
        message[i] = '\0';
    }
};

class InsufficientFundsException : public HospitalException {
public:
    InsufficientFundsException() : HospitalException("Insufficient balance. Please top up your account.") {
    }
    explicit InsufficientFundsException(const char* msg) : HospitalException(msg) {
    }
};

class InvalidInputException : public HospitalException {
public:
    InvalidInputException() : HospitalException("Invalid input. Please try again.") {
    }
    explicit InvalidInputException(const char* msg) : HospitalException(msg) {
    }
};

class SlotUnavailableException : public HospitalException {
public:
    SlotUnavailableException() : HospitalException("This time slot is already booked. Please choose another.") {
    }
    explicit SlotUnavailableException(const char* msg) : HospitalException(msg) {
    }
};

#endif