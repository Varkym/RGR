#ifndef GRONSFELD_CIPHER_H
#define GRONSFELD_CIPHER_H

#include "cipher_algorithm.h"
#include <string>
#include <vector>

class GronsfeldCipher : public CipherAlgorithm {
public:
    std::string encrypt(const std::string& data, const std::string& key) override;
    std::string decrypt(const std::string& data, const std::string& key) override;
    std::vector<uint8_t> encryptBinary(const std::vector<uint8_t>& data, const std::string& key) override;
    std::vector<uint8_t> decryptBinary(const std::vector<uint8_t>& data, const std::string& key) override;
    std::string generateKey() override;
    bool requiresKey() const override;
    std::string getName() const override;

private:
    int transformRussianChar(unsigned char c1, unsigned char c2, int key_digit, bool encrypt) const;
    bool isValidKey(const std::string& key) const;
};

#endif
