#include "crypto_tasks.h"
#include <iostream>
#include <limits>

using namespace std;

enum class Task {
    ATBASH = 1,
    TARABAR = 2, 
    GRONSFELD = 3,
    EXIT = 0
};

bool checkPassword() {
    const string correctPassword = "1905";
    string inputPassword;
    int attempts = 3;

    while (attempts > 0) {
        cout << "Пароль: ";
        getline(cin, inputPassword);

        if (inputPassword == correctPassword) {
            return true;
        } else {
            attempts--;
            if (attempts > 0) {
                cout << "Неверный пароль! Осталось попыток: " << attempts << endl;
            } else {
                cout << "Доступ запрещен! Неверный пароль." << endl;
                return false;
            }
        }
    }
    return false;
}

void displayMenu() {
    cout << "\nПеречень заданий" << endl;
    cout << "_______________________________" << endl;
    cout << "1. Шифр Атбаш" << endl;
    cout << "2. Тарабарская грамота" << endl;
    cout << "3. Шифр Гронсфельда" << endl;
    cout << "0. Выход" << endl;
    cout << "Выберите задание: ";
}

int main() {
    try {
        cout << "=== Encryption Algorithm RGR ===" << endl;
        
        if (!checkPassword()) {
            return 1;
        }
        
        cout << "Добро пожаловать!" << endl;
        
        Tasks::initializePlugins();
        
        int choice;
        do {
            displayMenu();
            cin >> choice;
            
            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Ошибка! Введите число от 0 до 3." << endl;
                continue;
            }
            
            cin.ignore(); 

            if (choice == static_cast<int>(Task::EXIT)) break;

            try {
                switch (static_cast<Task>(choice)) {
                    case Task::ATBASH: Tasks::Atbash(); break;
                    case Task::TARABAR: Tasks::Tarabar(); break;
                    case Task::GRONSFELD: Tasks::Gronsfeld(); break;
                    default: cout << "Неверный выбор! Введите число от 0 до 3." << endl; break;
                }
            } catch (const exception& e) {
                cout << "Ошибка при выполнении операции: " << e.what() << endl;
            }
            
        } while (true);
        
        cout << "Выход из программы." << endl;
        
    } catch (const exception& e) {
        cerr << "Критическая ошибка: " << e.what() << endl;
        return 1;
    }
    return 0;
}
