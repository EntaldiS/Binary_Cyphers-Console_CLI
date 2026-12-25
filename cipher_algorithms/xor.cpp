#include "xor.h"

bool xor_h::encrypt (std::vector<std::byte>& buffer, const std::string& key){ //XOR шифрование, енкрип- декрипт = одна функция
    if (key.empty()) //если ключ пустой
        return false;

    for (size_t i = 0; i < buffer.size(); i++)
        buffer[i] ^= static_cast<std::byte> (key [i % key.length()]);

    return true;
}

bool xor_h::decrypt (std::vector<std::byte>& buffer, const std::string& key){
    return encrypt(buffer, key);
}
