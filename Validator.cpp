#include "Validator.h"

int Validator::stringLenght(const char* s) {
    int i = 0;
    while (s[i] != '\0') {
        i++;
    }
    return i;
}

char Validator::toLowerChar(char c) {
    if (c >= 'A' && c <= 'Z') return (char)(c + 32);
    return c;
}

bool Validator::iequal(const char* a, const char* b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (toLowerChar(a[i]) != toLowerChar(b[i])) return false;
        ++i;
    }
    return a[i] == '\0' && b[i] == '\0';
}

bool Validator::isAllDigits(const char* s) {
    if (!s || s[0] == '\0') return false;
    for (int i = 0; s[i] != '\0'; ++i)
        if (s[i] < '0' || s[i] > '9') return false;
    return true;
}

bool Validator::isPositiveInt(const char* s) {
    if (!isAllDigits(s)) return false;
    int val = 0;
    for (int i = 0; s[i] != '\0'; ++i) val = val * 10 + (s[i] - '0');
    return val > 0;
}

bool Validator::isPositiveFloat(double value) {
    return value > 0.0;
}

bool Validator::isValidContact(const char* s) {
    return stringLenght(s) == 11 && isAllDigits(s);
}

bool Validator::isValidPassword(const char* s) {
    return stringLenght(s) >= 6;
}

bool Validator::isValidDate(const char* s, int currentYear) {
    if (stringLenght(s) != 10) {
        return false;
    }
    if (s[2] != '-' || s[5] != '-') {
        return false;
    }
    auto twoDigit = [&](int pos) -> int {
        if (s[pos] < '0' || s[pos] > '9') return -1;
        if (s[pos + 1] < '0' || s[pos + 1] > '9') return -1;
        return (s[pos] - '0') * 10 + (s[pos + 1] - '0');
        };
    auto fourDigit = [&](int pos) -> int {
        for (int k = 0; k < 4; ++k)
            if (s[pos + k] < '0' || s[pos + k] > '9') return -1;
        return (s[pos] - '0') * 1000 + (s[pos + 1] - '0') * 100
            + (s[pos + 2] - '0') * 10 + (s[pos + 3] - '0');
        };

    int day = twoDigit(0);
    int mon = twoDigit(3);
    int year = fourDigit(6);

    if (day < 1 || day  > 31) return false;
    if (mon < 1 || mon  > 12) return false;
    if (year < currentYear)     return false;
    return true;
}

bool Validator::isValidTimeSlot(const char* s) {
    const char* slots[] = {
        "09:00","10:00","11:00","12:00",
        "13:00","14:00","15:00","16:00"
    };
    for (int i = 0; i < 8; ++i)
        if (iequal(s, slots[i])) return true;
    return false;
}

bool Validator::isValidGender(const char* s) {
    return stringLenght(s) == 1 && (s[0] == 'M' || s[0] == 'F');
}

bool Validator::isValidAge(int age) {
    return age > 0 && age < 150;
}

bool Validator::isValidMenuChoice(int choice, int max) {
    return choice >= 1 && choice <= max;
}

bool Validator::isValidName(const char* s, int maxLen) {
    int len = stringLenght(s);
    return len > 0 && len < maxLen;
}

bool Validator::isValidId(int id) {
    return id > 0;
}