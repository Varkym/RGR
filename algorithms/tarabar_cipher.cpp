#include "tarabar_cipher.h"
#include <stdexcept>
#include <string>
#include <vector>

std::string TarabarCipher::encrypt(const std::string& data, const std::string& key) {
    if (!key.empty()) {
        throw std::runtime_error("Тарабарская грамота не требует ключа");
    }
    
    std::string result;
    
    for (size_t i = 0; i < data.length(); ) {
        unsigned char c = data[i];
        
        // Однобайтовые символы (ASCII)
        if ((c & 0x80) == 0) {
            result += c;
            i++;
        }
        // Двухбайтовые символы UTF-8
        else if ((c & 0xE0) == 0xC0) {
            if (i + 1 < data.length()) {
                unsigned char c1 = data[i];
                unsigned char c2 = data[i + 1];
                uint16_t char_code = ((c1 & 0x1F) << 6) | (c2 & 0x3F);
                
                // Тарабарская замена ТОЛЬКО для русских согласных
                uint16_t new_char_code = computeRussianTarabar(char_code);
                
                // Преобразуем обратно в UTF-8
                result += static_cast<char>(0xD0 | ((new_char_code >> 6) & 0x1F));
                result += static_cast<char>(0x80 | (new_char_code & 0x3F));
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

uint16_t TarabarCipher::computeRussianTarabar(uint16_t char_code) const {
    const uint16_t russian_consonants[] = {
        0x0411, 0x0412, 0x0413, 0x0414, 0x0416, 0x0417, 0x041A, 0x041B, 0x041C, 0x041D, // Б-Н
        0x041F, 0x0420, 0x0421, 0x0422, 0x0424, 0x0425, 0x0426, 0x0427, 0x0428, 0x0429  // П-Щ
    };
    
    bool is_lower = (char_code >= 0x0430);
    uint16_t base_code = is_lower ? char_code - 0x20 : char_code;
    
    int position = -1;
    for (int i = 0; i < 20; i++) {
        if (russian_consonants[i] == base_code) {
            position = i;
            break;
        }
    }

    if (position != -1) {
        int new_position = 19 - position;
        uint16_t new_base_code = russian_consonants[new_position];
        return is_lower ? new_base_code + 0x20 : new_base_code;
    }
    
    return char_code;
}

std::string TarabarCipher::decrypt(const std::string& data, const std::string& key) {
    return encrypt(data, key);
}

std::vector<uint8_t> TarabarCipher::encryptBinary(const std::vector<uint8_t>& data, const std::string& key) {
    if (!key.empty()) {
        throw std::runtime_error("Тарабарская грамота не требует ключа");
    }
    
    std::string text(data.begin(), data.end());
    std::string encrypted = encrypt(text, key);
    return std::vector<uint8_t>(encrypted.begin(), encrypted.end());
}

std::vector<uint8_t> TarabarCipher::decryptBinary(const std::vector<uint8_t>& data, const std::string& key) {
    return encryptBinary(data, key);
}

std::string TarabarCipher::generateKey() {
    return "";
}

bool TarabarCipher::requiresKey() const {
    return false;
}

std::string TarabarCipher::getName() const {
    return "Тарабарская грамота";
}

uint8_t TarabarCipher::transformByte(uint8_t byte) const {
    return byte;
}

extern "C" {
    CipherAlgorithm* create_cipher() {
        return new TarabarCipher();
    }
    
    const char* get_algorithm_name() {
        return "Тарабарская грамота";
    }
}
