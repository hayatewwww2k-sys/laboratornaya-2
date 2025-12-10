#ifndef SIGN_MANAGER_H
#define SIGN_MANAGER_H

#include "sign.h"

class SignManager {
private:
    SIGN* signs;
    int size;
    int capacity;

    void resize();

public:
    SignManager();
    ~SignManager();

    void addSign();
    void addSignAtPosition(int position);
    void editSign(int index);
    void removeSign(int index);
    void sortByZodiac();
    void printByMonth(int month);
    void printAllSigns();
};

#endif // SIGN_MANAGER_H