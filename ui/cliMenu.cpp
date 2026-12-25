#include "cliMenu.h"
#include "../fileOperations/fileProcessing.h"
#include "../cipher_algorithms/ICipher.h"
#include "../cipher_algorithms/rc4.h"
#include "../cipher_algorithms/xor.h"
#include "../cipher_algorithms/xtea.h"

#include <memory>
#include <iostream>
#include <vector>
#include <string>

bool cliMenu::commandLineParser (const std::vector<std::string>& commandLine){
    // algorythm, key, [in- read] fileNameRead, [in- write] fileNameWrite
    //если хтеа, то шифрац. хтеа1, дешифр. хтеа2
    //при шифрации хтеа ключ создается программно
    if (commandLine.size () == 4){ //смотрим уже в переданном векторе аргументов что имеем 4 аргумента
        algorythmName = commandLine [0];
        key = commandLine [1];
        fileNameRead = commandLine [2];
        fileNameWrite = commandLine [3];
        return true;
    }
    return false;
}

bool cliMenu::dataValidation (){ //проверка валидации введенных данных с консоли
    if (key.empty() || algorythmName.empty()){
        std::cerr << "Key or algorythm name is empty!" << std::endl;
        return false;
    }
    if ((algorythmName !="xor") && ((algorythmName != "rc4")) && (algorythmName != "xtea1") && (algorythmName != "xtea2")){
        std::cerr << "Wrong algorythm name!" << std::endl;
        return false;
    }
    return true;
}

bool cliMenu::printGeneratedKey (){

    std::cout << "Your generated key is " << key << "\n"; //вывод сгенерированного 16 байтного ключа
    std::cout << "Copy key and cover it with \"\" brackets\n";
    return true;
}

bool cliMenu::cliRun (const std::vector<std::string>& commandLine){



    if (commandLine[0] == "getkey"){
        key = ICipher::generateKey();
        printGeneratedKey ();
        return true;
    }

    commandLineParser (commandLine); //если юзер хочет запустить алгоритм
    if (dataValidation()){ //если все данные верны
        fileProcessing file;

        if (!file.readFile(fileNameRead)){
            std::cerr << "File reading error!" << std::endl;
            return false;
        }

        std::unique_ptr<ICipher> cipher;

        if (algorythmName == "xor") cipher = std::make_unique<xor_h>();
        if (algorythmName == "rc4") cipher = std::make_unique<rc4>();
        if ((algorythmName == "xtea1") || (algorythmName == "xtea2")) cipher = std::make_unique<xtea>();

        if (cipher){
            if (algorythmName == "xtea2") {
                if (key.length() != 16) {
                    std::cerr << "XTEA key must be 16 characters long!\n";
                    return false;
                }
                cipher->decrypt(file.sendBuffer(), key);
            }
            else {
                if (algorythmName == "xtea1" && key.length() != 16) {
                    std::cerr << "XTEA key must be 16 characters long! Generating new one...\n";
                    key = ICipher::generateKey();
                    printGeneratedKey();
                }
                cipher->encrypt(file.sendBuffer(), key);
            }
        }

        if (!file.writeFile(fileNameWrite)){
            std::cerr << "File writting error!" << std::endl;
            return false;
        }
        std::cout << "===DONE!===" << std::endl;
        return true;
    }
    else
        return false;
}
