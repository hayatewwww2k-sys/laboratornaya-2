#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include "sign.h"
#include "sign_manager.h"

using namespace std;

// Функция для подсчета вхождений слова в предложении
int countWordOccurrences(const string& sentence, const string& word) {
    int count = 0;
    size_t pos = sentence.find(word);

    while (pos != string::npos) {
        if ((pos == 0 || !isalnum(sentence[pos - 1])) &&
            (pos + word.length() == sentence.length() || !isalnum(sentence[pos + word.length()]))) {
            ++count;
        }
        pos = sentence.find(word, pos + 1);
    }

    return count;
}

// Функция для разделения текста на предложения
vector<string> splitIntoSentences(const string& text) {
    vector<string> sentences;
    stringstream ss(text);
    string sentence;

    while (getline(ss, sentence, '.')) {
        sentence.erase(0, sentence.find_first_not_of(" \t\n\r"));
        sentence.erase(sentence.find_last_not_of(" \t\n\r") + 1);
        if (!sentence.empty()) sentences.push_back(sentence);
    }

    return sentences;
}

// Главная программа
int main() {
    SignManager manager;
    int choice;

    while (true) {
        cout << "\nMain Menu:\n"
            << "1. Work with SIGN objects\n"
            << "2. Process text file\n"
            << "3. Exit\n"
            << "Choose an action: ";
        cin >> choice;

        if (choice == 1) {
            // Меню для работы с объектами SIGN
            while (true) {
                cout << "\nSIGN Menu:\n"
                    << "1. Add record\n"
                    << "2. Add record at specific position\n"
                    << "3. Edit record\n"
                    << "4. Delete record\n"
                    << "5. Sort records by zodiac signs\n"
                    << "6. Display records by month\n"
                    << "7. Display all records\n"
                    << "8. Return to main menu\n"
                    << "Choose an action: ";
                int subChoice;
                cin >> subChoice;

                if (subChoice == 1) {
                    manager.addSign();
                }
                else if (subChoice == 2) {
                    int position;
                    cout << "Enter position for insertion: ";
                    cin >> position;
                    manager.addSignAtPosition(position - 1); // Индексация с 1
                }
                else if (subChoice == 3) {
                    int index;
                    cout << "Enter index for editing: ";
                    cin >> index;
                    manager.editSign(index - 1); // Индексация с 1
                }
                else if (subChoice == 4) {
                    int index;
                    cout << "Enter index for deletion: ";
                    cin >> index;
                    manager.removeSign(index - 1); // Индексация с 1
                }
                else if (subChoice == 5) {
                    manager.sortByZodiac();
                }
                else if (subChoice == 6) {
                    int month;
                    cout << "Enter month: ";
                    cin >> month;
                    manager.printByMonth(month);
                }
                else if (subChoice == 7) {
                    manager.printAllSigns();
                }
                else if (subChoice == 8) {
                    break;
                }
                else {
                    cout << "Invalid choice. Try again.\n";
                }
            }
        }
        else if (choice == 2) {
            // Обработка текстового файла
            string fileName, word;
            cout << "Enter file name: ";
            cin >> fileName;
            cout << "Enter word to search: ";
            cin >> word;

            ifstream file(fileName);
            if (!file.is_open()) {
                cerr << "Error: Unable to open file.\n";
                continue;
            }

            stringstream buffer;
            buffer << file.rdbuf();
            string text = buffer.str();
            file.close();

            vector<string> sentences = splitIntoSentences(text);
            for (const auto& sentence : sentences) {
                int occurrences = countWordOccurrences(sentence, word);
                cout << sentence << ". (The word \"" << word << "\" appears " << occurrences << " time(s))\n";
            }
        }
        else if (choice == 3) {
            break;
        }
        else {
            cout << "Invalid choice. Try again.\n";
        }
    }

    return 0;
}