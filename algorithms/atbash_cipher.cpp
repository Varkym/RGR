#include "atbash_cipher.h"
#include <stdexcept>
#include <iostream>

using namespace std;

string AtbashCipher::encrypt(const string& data, const string& key) {
    if (!key.empty()) {
        throw runtime_error("Алгоритм Атбаш не требует ключа");
    }
    
    string result;
    result.reserve(data.length());
    
    for (size_t i = 0; i < data.length(); ) {
        unsigned char c = data[i];
        
        // Однобайтовые символы (ASCII)
        if ((c & 0x80) == 0) {
            if (c >= 'A' && c <= 'Z') {
                result += 'Z' - (c - 'A');
            }
            else if (c >= 'a' && c <= 'z') {
                result += 'z' - (c - 'a');
            }
            else {
                result += c;
            }
            i++;
        }
        // Двухбайтовые символы UTF-8
        else if ((c & 0xE0) == 0xC0) {
            if (i + 1 < data.length()) {
                unsigned char c1 = data[i];
                unsigned char c2 = data[i + 1];
                

                if (c1 == 0xD0) {
                    if (c2 >= 0x90 && c2 <= 0xAF) {
                        uint8_t new_c2 = 0xAF - (c2 - 0x90);
                        result += static_cast<char>(0xD0);
                        result += static_cast<char>(new_c2);
                    }
  
                    else if (c2 >= 0xB0 && c2 <= 0xBF) {
                
                        uint8_t offset = c2 - 0xB0;
                        uint8_t new_c2 = 0x8F - offset;
                        result += static_cast<char>(0xD1);
                        result += static_cast<char>(new_c2);
                    }
  
                    else if (c2 == 0x81) {
                        result += static_cast<char>(0xD0);
                        result += static_cast<char>(0xAF);
                    }
                    else {
                        result += c1;
                        result += c2;
                    }
                }
                else if (c1 == 0xD1) {
               
                    if (c2 >= 0x80 && c2 <= 0x8F) {
                       
                        uint8_t offset = c2 - 0x80;
                        uint8_t new_c2 = 0xBF - offset;
                        result += static_cast<char>(0xD0);
                        result += static_cast<char>(new_c2);
                    }
                    
                    else if (c2 == 0x91) {
                        result += static_cast<char>(0xD0);
                        result += static_cast<char>(0xB0);
                    }
                    else {
                        result += c1;
                        result += c2;
                    }
                }
                else {
                    result += c1;
                    result += c2;
                }
                i += 2;
            } else {
                result += c;
                i++;
            }
        }
        else {
            result += c;
            i++;
        }
    }
    
    return result;
}

string AtbashCipher::decrypt(const string& data, const string& key) {
    return encrypt(data, key);
}

vector<uint8_t> AtbashCipher::encryptBinary(const vector<uint8_t>& data, const string& key) {
    if (!key.empty()) {
        throw runtime_error("Алгоритм Атбаш не требует ключа");
    }
    
    cout << " Отладка Атбаш: шифрование " << data.size() << " байт" << endl;
    
    vector<uint8_t> result;
    result.reserve(data.size());
    
    for (uint8_t byte : data) {
        result.push_back(255 - byte);
    }
    
    cout << " Результат: " << result.size() << " байт" << endl;
    cout << "Картинка зашифрована!" << endl;
    
    return result;
}

vector<uint8_t> AtbashCipher::decryptBinary(const vector<uint8_t>& data, const string& key) {
    return encryptBinary(data, key);
}

string AtbashCipher::generateKey() {
    return "";
}

bool AtbashCipher::requiresKey() const {
    return false;
}

string AtbashCipher::getName() const {
    return "Шифр Атбаш";
}

uint8_t AtbashCipher::transformByte(uint8_t byte) const {
    if (byte >= 'A' && byte <= 'Z') {
        return 'Z' - (byte - 'A');
    }
    else if (byte >= 'a' && byte <= 'z') {
        return 'z' - (byte - 'a');
    }
    return byte;
}

extern "C" {
    CipherAlgorithm* create_cipher() {
        return new AtbashCipher();
    }
    
    const char* get_algorithm_name() {
        return "Шифр Атбаш";
    }
}
