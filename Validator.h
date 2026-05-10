#ifndef VALIDATOR_H
#define VALIDATOR_H

class Validator {
public:
    static bool isPositiveInt(const char* s);

    static bool isPositiveFloat(double value);

    static bool isValidContact(const char* s);

    static bool isValidPassword(const char* s);

    static bool isValidDate(const char* s, int currentYear);

    static bool isValidTimeSlot(const char* s);

    static bool isValidGender(const char* s);

    static bool isValidAge(int age);

    static bool isValidMenuChoice(int choice, int max);

    static bool isValidName(const char* s, int maxLen);

    static bool isValidId(int id);

    static char toLowerChar(char c);

    static bool iequal(const char* a, const char* b);

    static bool isAllDigits(const char* s);

    static int stringLenght(const char* s);
};

#endif