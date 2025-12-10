#include "sign_manager.h"
#include <iostream>
#include <algorithm>

// Конструктор
SignManager::SignManager() : signs(new SIGN[10]), size(0), capacity(10) {}

// Деструктор
SignManager::~SignManager() { delete[] signs; }

// Увеличение вместимости массива
void SignManager::resize() {
    capacity *= 2;
    SIGN* newSigns = new SIGN[capacity];
    for (int i = 0; i < size; ++i) {
        newSigns[i] = signs[i];
    }
    delete[] signs;
    signs = newSigns;
}

// Добавление записи
void SignManager::addSign() {
    if (size == capacity) resize();
    std::cin >> signs[size++];
}

// Добавление записи на указанную позицию
void SignManager::addSignAtPosition(int position) {
    if (position < 0 || position > size) {
        std::cout << "Error: Invalid position.\n";
        return;
    }
    if (size == capacity) resize();

    for (int i = size; i > position; --i) {
        signs[i] = signs[i - 1];
    }
    std::cin >> signs[position];
    ++size;
}

// Редактирование записи
void SignManager::editSign(int index) {
    if (index < 0 || index >= size) {
        std::cout << "Error: Invalid index.\n";
        return;
    }
    std::cout << "Editing record:\n";
    std::cin >> signs[index];
}

// Удаление записи
void SignManager::removeSign(int index) {
    if (index < 0 || index >= size) {
        std::cout << "Error: Invalid index.\n";
        return;
    }
    for (int i = index; i < size - 1; ++i) {
        signs[i] = signs[i + 1];
    }
    --size;
}

// Сортировка записей по знакам зодиака
void SignManager::sortByZodiac() {
    std::sort(signs, signs + size, [](const SIGN& a, const SIGN& b) {
        return strcmp(a.getZodiac(), b.getZodiac()) < 0;
        });
    std::cout << "Records sorted by zodiac signs.\n";
}

// Вывод записей по месяцу
void SignManager::printByMonth(int month) {
    bool found = false;
    for (int i = 0; i < size; ++i) {
        if (signs[i].getBirthday()[1] == month) {
            std::cout << signs[i] << "\n";
            found = true;
        }
    }
    if (!found) std::cout << "No records for the specified month.\n";
}

// Вывод всех записей
void SignManager::printAllSigns() {
    if (size == 0) {
        std::cout << "No records to display.\n";
        return;
    }
    for (int i = 0; i < size; ++i) {
        std::cout << i + 1 << ". " << signs[i] << "\n";
    }
}