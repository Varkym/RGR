#ifndef CIPHER_ALGORITHM_H
#define CIPHER_ALGORITHM_H

#include <string>
#include <vector>
#include <cstdint>

class CipherAlgorithm {
public:
    virtual ~CipherAlgorithm() = default;
    
    virtual std::string encrypt(const std::string& data, const std::string& key) = 0;
    virtual std::string decrypt(const std::string& data, const std::string& key) = 0;
    virtual std::vector<uint8_t> encryptBinary(const std::vector<uint8_t>& data, const std::string& key) = 0;
    virtual std::vector<uint8_t> decryptBinary(const std::vector<uint8_t>& data, const std::string& key) = 0;
    virtual std::string generateKey() = 0;
    virtual bool requiresKey() const = 0;
    virtual std::string getName() const = 0;
};

#endif
