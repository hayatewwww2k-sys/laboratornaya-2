#ifndef SIGN_H
#define SIGN_H

#include <iostream>
#include <cstring>

class SIGN {
private:
    char name[100]; // Имя
    char zodiac[20]; // Знак зодиака
    int birthday[3]; // День, месяц, год

public:
    // Конструкторы
    SIGN();
    SIGN(const char* name, const char* zodiac, int day, int month, int year);

    // Методы доступа
    void setName(const char* newName);
    void setZodiac(const char* newZodiac);
    void setBirthday(int day, int month, int year);

    const char* getName() const;
    const char* getZodiac() const;
    const int* getBirthday() const;

    // Перегрузка операторов
    friend std::ostream& operator<<(std::ostream& os, const SIGN& sign);
    friend std::istream& operator>>(std::istream& is, SIGN& sign);
};

#endif // SIGN_H