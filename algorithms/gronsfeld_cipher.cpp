#include "gronsfeld_cipher.h"
#include <stdexcept>
#include <random>
#include <algorithm>
#include <cctype>
#include <string>
#include <vector>

std::string GronsfeldCipher::encrypt(const std::string& data, const std::string& key) {
    if (key.empty()) {
        throw std::runtime_error("Шифр Гронсфельда требует ключ");
    }
    
    if (!isValidKey(key)) {
        throw std::runtime_error("Ключ должен содержать только цифры 0-9");
    }
    
    std::string result;
    size_t key_index = 0;
    
    for (size_t i = 0; i < data.length(); ) {
        unsigned char c = data[i];
        
        // Русские буквы в UTF-8 (2 байта)
        if ((c & 0xE0) == 0xC0 && i + 1 < data.length()) {
            unsigned char c1 = data[i];
            unsigned char c2 = data[i + 1];
            
            // Проверяем что это русская буква (включая Ё/ё)
            if ((c1 == 0xD0 && c2 >= 0x90 && c2 <= 0xBF) ||
                (c1 == 0xD1 && c2 >= 0x80 && c2 <= 0x8F) ||
                (c1 == 0xD0 && c2 == 0x81) || // Ё
                (c1 == 0xD1 && c2 == 0x91)) { // ё
                
                int key_digit = key[key_index % key.length()] - '0';
                int new_char_code = transformRussianChar(c1, c2, key_digit, true);
                
                // Преобразуем обратно в UTF-8
                result += static_cast<char>(0xD0 | ((new_char_code >> 6) & 0x1F));
                result += static_cast<char>(0x80 | (new_char_code & 0x3F));
                
                key_index++;
                i += 2;
            } else {
                result += c1;
                result += c2;
                i += 2;
            }
        }
        // Английские буквы (1 байт)
        else if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
            int key_digit = key[key_index % key.length()] - '0';
            char base = std::isupper(c) ? 'A' : 'a';
            
            int char_pos = c - base;
            int new_pos = (char_pos + key_digit) % 26;
            
            result += static_cast<char>(base + new_pos);
            key_index++;
            i++;
        }
        else {
            result += c;
            i++;
        }
    }
    
    return result;
}

std::string GronsfeldCipher::decrypt(const std::string& data, const std::string& key) {
    if (key.empty()) {
        throw std::runtime_error("Шифр Гронсфельда требует ключ");
    }
    
    if (!isValidKey(key)) {
        throw std::runtime_error("Ключ должен содержать только цифры 0-9");
    }
    
    std::string result;
    size_t key_index = 0;
    
    for (size_t i = 0; i < data.length(); ) {
        unsigned char c = data[i];
        
        // Русские буквы в UTF-8 (2 байта)
        if ((c & 0xE0) == 0xC0 && i + 1 < data.length()) {
            unsigned char c1 = data[i];
            unsigned char c2 = data[i + 1];
            
            // Проверяем что это русская буква (включая Ё/ё)
            if ((c1 == 0xD0 && c2 >= 0x90 && c2 <= 0xBF) ||
                (c1 == 0xD1 && c2 >= 0x80 && c2 <= 0x8F) ||
                (c1 == 0xD0 && c2 == 0x81) || // Ё
                (c1 == 0xD1 && c2 == 0x91)) { // ё
                
                int key_digit = key[key_index % key.length()] - '0';
                int new_char_code = transformRussianChar(c1, c2, key_digit, false);
                
                result += static_cast<char>(0xD0 | ((new_char_code >> 6) & 0x1F));
                result += static_cast<char>(0x80 | (new_char_code & 0x3F));
                
                key_index++;
                i += 2;
            } else {
                result += c1;
                result += c2;
                i += 2;
            }
        }
        // Английские буквы (1 байт)
        else if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
            int key_digit = key[key_index % key.length()] - '0';
            char base = std::isupper(c) ? 'A' : 'a';
            
            int char_pos = c - base;
            int new_pos = (char_pos - key_digit + 26) % 26;
            
            result += static_cast<char>(base + new_pos);
            key_index++;
            i++;
        }
        else {
            // Все остальные символы
            result += c;
            i++;
        }
    }
    
    return result;
}

std::vector<uint8_t> GronsfeldCipher::encryptBinary(const std::vector<uint8_t>& data, const std::string& key) {
    if (key.empty()) {
        throw std::runtime_error("Шифр Гронсфельда требует ключ");
    }
    
    std::string text(data.begin(), data.end());
    std::string encrypted = encrypt(text, key);
    return std::vector<uint8_t>(encrypted.begin(), encrypted.end());
}

std::vector<uint8_t> GronsfeldCipher::decryptBinary(const std::vector<uint8_t>& data, const std::string& key) {
    if (key.empty()) {
        throw std::runtime_error("Шифр Гронсфельда требует ключ");
    }
    
    std::string text(data.begin(), data.end());
    std::string decrypted = decrypt(text, key);
    return std::vector<uint8_t>(decrypted.begin(), decrypted.end());
}

std::string GronsfeldCipher::generateKey() {
    std::random_device rd;
    std::mt19937 gen(rd());
    
    // Генерация ключа из цифр (длина 4-8 цифр)
    size_t length = 4 + (gen() % 5);
    std::string key;
    key.reserve(length);
    
    for (size_t i = 0; i < length; i++) {
        key += static_cast<char>('0' + (gen() % 10));
    }
    
    return key;
}

bool GronsfeldCipher::requiresKey() const {
    return true;
}

std::string GronsfeldCipher::getName() const {
    return "Шифр Гронсфельда";
}

int GronsfeldCipher::transformRussianChar(unsigned char c1, unsigned char c2, int key_digit, bool encrypt) const {
    const int RUSSIAN_SIZE = 33; // 33 буквы включая Ё
    uint16_t char_code;
    bool is_upper;

    // Декодирование UTF-8 в Unicode
    if (c1 == 0xD0) {
        if (c2 == 0x81) { 
            char_code = 0x0401; is_upper = true; // Ё
        }
        else if (c2 >= 0x90 && c2 <= 0x9F) { 
            char_code = 0x0410 + (c2 - 0x90); is_upper = true; // А-П
        }
        else if (c2 >= 0xA0 && c2 <= 0xAF) { 
            char_code = 0x0420 + (c2 - 0xA0); is_upper = true; // Р-Я
        }
        else if (c2 >= 0xB0 && c2 <= 0xBF) { 
            char_code = 0x0430 + (c2 - 0xB0); is_upper = false; // а-п
        }
        else { 
            return (c1 << 8) | c2; 
        }
    } 
    else if (c1 == 0xD1) {
        if (c2 == 0x91) { 
            char_code = 0x0451; is_upper = false; // ё
        }
        else if (c2 >= 0x80 && c2 <= 0x8F) { 
            char_code = 0x0440 + (c2 - 0x80); is_upper = false; // р-я
        }
        else { 
            return (c1 << 8) | c2; 
        }
    } 
    else { 
        return (c1 << 8) | c2; 
    }

    uint16_t base = is_upper ? 0x0410 : 0x0430;
    uint16_t yo_char = is_upper ? 0x0401 : 0x0451;
    
    int char_pos;
    if (char_code == yo_char) {
        char_pos = 6; // Ё/ё на позиции 6
    } else {
        char_pos = char_code - base;
        if (char_pos >= 6) { // После Е/е идет Ё/ё
            char_pos++; // Сдвигаем на 1 для Ё/ё
        }
    }

    int new_pos;
    if (encrypt) {
        new_pos = (char_pos + key_digit) % RUSSIAN_SIZE;
    } else {
        new_pos = (char_pos - key_digit + RUSSIAN_SIZE) % RUSSIAN_SIZE;
    }

    // Преобразуем обратно в Unicode
    uint16_t new_char_code;
    if (new_pos == 6) {
        new_char_code = yo_char; // Ё/ё
    } else if (new_pos > 6) {
        new_char_code = base + new_pos - 1; // Учитываем сдвиг для Ё/ё
    } else {
        new_char_code = base + new_pos; // А-Е, а-е
    }

    return new_char_code;
}

bool GronsfeldCipher::isValidKey(const std::string& key) const {
    for (char c : key) {
        if (c < '0' || c > '9') {
            return false;
        }
    }
    return true;
}

extern "C" {
    CipherAlgorithm* create_cipher() {
        return new GronsfeldCipher();
    }
    
    const char* get_algorithm_name() {
        return "Шифр Гронсфельда";
    }
}
