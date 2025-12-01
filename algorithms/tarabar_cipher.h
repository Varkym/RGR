#ifndef TARABAR_CIPHER_H
#define TARABAR_CIPHER_H

#include "cipher_algorithm.h"
#include <string>
#include <vector>

class TarabarCipher : public CipherAlgorithm {
public:
    std::string encrypt(const std::string& data, const std::string& key) override;
    std::string decrypt(const std::string& data, const std::string& key) override;
    std::vector<uint8_t> encryptBinary(const std::vector<uint8_t>& data, const std::string& key) override;
    std::vector<uint8_t> decryptBinary(const std::vector<uint8_t>& data, const std::string& key) override;
    std::string generateKey() override;
    bool requiresKey() const override;
    std::string getName() const override;

private:
    uint8_t transformByte(uint8_t byte) const; 
    uint16_t computeRussianTarabar(uint16_t char_code) const;
};

#endif
