#pragma once

#ifndef XTEA_H
#define XTEA_H

#include "ICipher.h"
#include <vector>
#include <string>
#include <array>
#include <cstdint>

class xtea : public ICipher {
public:
    bool encrypt (std::vector<std::byte>& buffer, const std::string& key) override;
    bool decrypt (std::vector<std::byte>& buffer, const std::string& key) override;
private:
    const uint32_t delta = 0x9E3779B9;
    std::array<uint32_t, 4> getKeyUINT32 (const std::string& key);
    void xtea64BitsPadding (std::vector <std::byte>& buffer);
    bool xtea64BitsUnpadding (std::vector<std::byte>& buffer);
    void xteaDecomposeBuffer (std::vector<std::byte>& buffer, uint32_t& v0, uint32_t& v1, size_t& offset);
    void xteaComposeBuffer (std::vector<std::byte>& buffer, uint32_t& v0, uint32_t& v1, size_t offset);
    void xtea32RoundsCalc (uint32_t& v0, uint32_t& v1, std::array<uint32_t, 4>& keyBin);
    void xtea32RoundsReverseCalc (uint32_t& v0, uint32_t& v1, const std::array<uint32_t, 4>& keyBin);
    bool xteaEncrypt (std::vector<std::byte>& buffer, const std::string& key); //xtea шифрование с 16 байтным ключом
    bool xteaDecrypt (std::vector<std::byte>& buffer, const std::string& key); //xtea дешифрование
};

#endif // XTEA_H
