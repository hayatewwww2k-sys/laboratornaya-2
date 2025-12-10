#include "sign.h"
#include <iostream>
#include <cstring>

// Конструктор без параметров
SIGN::SIGN() {
    strcpy_s(name, sizeof(name), "Unknown");
    strcpy_s(zodiac, sizeof(zodiac), "Unknown");
    birthday[0] = 0;
    birthday[1] = 0;
    birthday[2] = 0;
}

// Конструктор с параметрами
SIGN::SIGN(const char* name, const char* zodiac, int day, int month, int year) {
    setName(name);
    setZodiac(zodiac);
    setBirthday(day, month, year);
}

// Методы доступа
void SIGN::setName(const char* newName) { strcpy_s(name, sizeof(name), newName); }
void SIGN::setZodiac(const char* newZodiac) { strcpy_s(zodiac, sizeof(zodiac), newZodiac); }
void SIGN::setBirthday(int day, int month, int year) {
    if (day < 1 || day > 31 || month < 1 || month > 12) throw std::invalid_argument("Invalid date!");
    birthday[0] = day;
    birthday[1] = month;
    birthday[2] = year;
}

const char* SIGN::getName() const { return name; }
const char* SIGN::getZodiac() const { return zodiac; }
const int* SIGN::getBirthday() const { return birthday; }

// Перегрузка операторов
std::ostream& operator<<(std::ostream& os, const SIGN& sign) {
    os << "Name: " << sign.name << ", Zodiac: " << sign.zodiac
        << ", Date of Birth: " << sign.birthday[0] << "." << sign.birthday[1] << "." << sign.birthday[2];
    return os;
}

std::istream& operator>>(std::istream& is, SIGN& sign) {
    std::cout << "Enter name: ";
    is >> sign.name;
    std::cout << "Enter zodiac: ";
    is >> sign.zodiac;
    std::cout << "Enter date of birth (day month year): ";
    is >> sign.birthday[0] >> sign.birthday[1] >> sign.birthday[2];
    return is;
}