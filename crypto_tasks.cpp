#include "crypto_tasks.h"
#include "file_processor/file_processor.h"
#include <iostream>
#include <string>
#include <fstream>
#include <limits>

using namespace std;

PluginManager Tasks::pluginManager;

bool Tasks::initializePlugins() {
    return pluginManager.loadPlugins();
}

void Tasks::Atbash() {
    cout << "\nШифр Атбаш" << endl;
    cout << "_______________________________" << endl;
    
    CipherAlgorithm* algorithm = pluginManager.getAlgorithm("Шифр Атбаш");
    if (!algorithm) {
        cout << "Плагин не найден. Функциональность недоступна." << endl;
        return;
    }
    
    cout << "1. Шифрование текста" << endl;
    cout << "2. Дешифрование текста" << endl;
    cout << "3. Шифрование файла" << endl;
    cout << "4. Дешифрование файла" << endl;
    cout << "Выберите операцию: ";
    
    int opChoice;
    cin >> opChoice;
    
    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Ошибка! Введите число от 1 до 4." << endl;
        return;
    }
    
    cin.ignore();
    
    try {
        if (opChoice == 1 || opChoice == 2) {
            string text;
            cout << (opChoice == 1 ? "Введите текст для шифрования: " : "Введите текст для дешифрования: ");
            getline(cin, text);
            
            string result = (opChoice == 1) ? algorithm->encrypt(text, "") : algorithm->decrypt(text, "");
            cout << "Результат: " << result << endl;
            
            string filename;
            cout << "Введите имя файла для сохранения результата: ";
            getline(cin, filename);
            
            ofstream outputFile(filename);
            if (outputFile.is_open()) {
                outputFile << result;
                outputFile.close();
                cout << "Результат также сохранен в файл: " << filename << endl;
            } else {
                cout << "Ошибка: не удалось записать в файл " << filename << endl;
            }
            
        } else if (opChoice == 3 || opChoice == 4) {
            string inputPath, outputPath;
            cout << "Введите путь к исходному файлу: ";
            getline(cin, inputPath);
            
            ifstream test(inputPath, ios::binary);
            if (!test) {
                cout << "Файл не существует: " << inputPath << endl;
                return;
            }
            test.close();
            
            cout << "Введите путь для результирующего файла: ";
            getline(cin, outputPath);
            
            auto fileData = FileProcessor::readFile(inputPath);
            vector<uint8_t> resultData = (opChoice == 3) ? 
                algorithm->encryptBinary(fileData, "") : 
                algorithm->decryptBinary(fileData, "");
            
            FileProcessor::writeFile(outputPath, resultData);
            cout << "Успешно! Результат сохранен в: " << outputPath << endl;
            
        } else {
            cout << "Неверный выбор операции! Введите число от 1 до 4." << endl;
        }
        
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << endl;
    }
    
    cout << "Нажмите Enter для выбора другого шифра";
    cin.ignore();
    cin.get();
}

void Tasks::Tarabar() {
    cout << "\nТарабарская грамота" << endl;
    cout << "_______________________________" << endl;
    
    CipherAlgorithm* algorithm = pluginManager.getAlgorithm("Тарабарская грамота");
    if (!algorithm) {
        cout << "Плагин не найден. Функциональность недоступна." << endl;
        return;
    }
    
    cout << "1. Шифрование текста" << endl;
    cout << "2. Дешифрование текста" << endl;
    cout << "3. Шифрование файла" << endl;
    cout << "4. Дешифрование файла" << endl;
    cout << "Выберите операцию: ";
    
    int opChoice;
    cin >> opChoice;
    
    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Ошибка! Введите число от 1 до 4." << endl;
        return;
    }
    
    cin.ignore();
    
    try {
        if (opChoice == 1 || opChoice == 2) {
            string text;
            cout << (opChoice == 1 ? "Введите текст для шифрования: " : "Введите текст для дешифрования: ");
            getline(cin, text);
            
            string result = (opChoice == 1) ? algorithm->encrypt(text, "") : algorithm->decrypt(text, "");
            cout << "Результат: " << result << endl;
            
            // Запрос имени файла для сохранения
            string filename;
            cout << "Введите имя файла для сохранения результата: ";
            getline(cin, filename);
            
            // Запись результата в указанный файл
            ofstream outputFile(filename);
            if (outputFile.is_open()) {
                outputFile << result;
                outputFile.close();
                cout << "Результат также сохранен в файл: " << filename << endl;
            } else {
                cout << "Ошибка: не удалось записать в файл " << filename << endl;
            }
            
        } else if (opChoice == 3 || opChoice == 4) {
            string inputPath, outputPath;
            cout << "Введите путь к исходному файлу: ";
            getline(cin, inputPath);
            
            ifstream test(inputPath, ios::binary);
            if (!test) {
                cout << "Файл не существует: " << inputPath << endl;
                return;
            }
            test.close();
            
            cout << "Введите путь для результирующего файла: ";
            getline(cin, outputPath);
            
            auto fileData = FileProcessor::readFile(inputPath);
            vector<uint8_t> resultData = (opChoice == 3) ? 
                algorithm->encryptBinary(fileData, "") : 
                algorithm->decryptBinary(fileData, "");
            
            FileProcessor::writeFile(outputPath, resultData);
            cout << "Успешно! Результат сохранен в: " << outputPath << endl;
            
        } else {
            cout << "Неверный выбор операции! Введите число от 1 до 4." << endl;
        }
        
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << endl;
    }
    
    cout << "Нажмите Enter для выбора другого шифра";
    cin.ignore();
    cin.get();
}

void Tasks::Gronsfeld() {
    cout << "\nШифр Гронсфельда" << endl;
    cout << "_______________________________" << endl;
    
    CipherAlgorithm* algorithm = pluginManager.getAlgorithm("Шифр Гронсфельда");
    if (!algorithm) {
        cout << "Плагин не найден. Функциональность недоступна." << endl;
        return;
    }
    
    cout << "1. Шифрование текста" << endl;
    cout << "2. Дешифрование текста" << endl;
    cout << "3. Шифрование файла" << endl;
    cout << "4. Дешифрование файла" << endl;
    cout << "5. Генерация ключа" << endl;
    cout << "Выберите операцию: ";
    
    int opChoice;
    cin >> opChoice;
    
    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Ошибка! Введите число от 1 до 5." << endl;
        return;
    }
    
    cin.ignore();
    
    try {
        if (opChoice == 1 || opChoice == 2) {
            string text;
            cout << (opChoice == 1 ? "Введите текст для шифрования: " : "Введите текст для дешифрования: ");
            getline(cin, text);
            
            string key;
            cout << "Выберите вариант ключа:" << endl;
            cout << "1. Сгенерировать автоматически" << endl;
            cout << "2. Ввести свой ключ" << endl;
            cout << "Ваш выбор: ";
            
            int keyChoice;
            cin >> keyChoice;
            
            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Ошибка! Введите 1 или 2." << endl;
                return;
            }
            
            cin.ignore();
            
            if (keyChoice == 1) {
                key = algorithm->generateKey();
                cout << "Сгенерированный ключ: " << key << endl;
            } else if (keyChoice == 2) {
                cout << "Введите ключ (только цифры): ";
                getline(cin, key);
            } else {
                cout << "Неверный выбор!" << endl;
                return;
            }
            
            string result = (opChoice == 1) ? algorithm->encrypt(text, key) : algorithm->decrypt(text, key);
            cout << "Результат: " << result << endl;
            
            // Запрос имени файла для сохранения
            string filename;
            cout << "Введите имя файла для сохранения результата: ";
            getline(cin, filename);
            
            // Запись результата в указанный файл
            ofstream outputFile(filename);
            if (outputFile.is_open()) {
                outputFile << result;
                outputFile.close();
                cout << "Результат также сохранен в файл: " << filename << endl;
            } else {
                cout << "Ошибка: не удалось записать в файл " << filename << endl;
            }
            
        } else if (opChoice == 3 || opChoice == 4) {
            string inputPath, outputPath;
            cout << "Введите путь к исходному файлу: ";
            getline(cin, inputPath);
            
            ifstream test(inputPath, ios::binary);
            if (!test) {
                cout << "Файл не существует: " << inputPath << endl;
                return;
            }
            test.close();
            
            string key;
            cout << "Введите ключ (только цифры): ";
            getline(cin, key);
            
            cout << "Введите путь для результирующего файла: ";
            getline(cin, outputPath);
            
            auto fileData = FileProcessor::readFile(inputPath);
            vector<uint8_t> resultData = (opChoice == 3) ? 
                algorithm->encryptBinary(fileData, key) : 
                algorithm->decryptBinary(fileData, key);
            
            FileProcessor::writeFile(outputPath, resultData);
            cout << "Успешно! Результат сохранен в: " << outputPath << endl;
            
        } else if (opChoice == 5) {
            string key = algorithm->generateKey();
            cout << "Сгенерированный ключ: " << key << endl;
            
        } else {
            cout << "Неверный выбор операции! Введите число от 1 до 5." << endl;
        }
        
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << endl;
    }
    
    cout << "Нажмите Enter для выбора другого шифра";
    cin.ignore();
    cin.get();
}
