#include "../cipher_algorithms/ICipher.h"
#include <random>
#include <string>

std::string ICipher::generateKey (){ // генерация случайного ключа из 16ти символов
    std::string dictionary = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()-_=+[]{}<>?",
                key = "";
    uint32_t keyLength = 16; //длина ключа

    std::random_device rand;
    std::mt19937 generator (rand ());
    std::uniform_int_distribution<> distribution (0, dictionary.size() - 1);

    for (uint32_t i = 0; i < keyLength; i++)
        key += dictionary [distribution (generator)];

    return key;
}