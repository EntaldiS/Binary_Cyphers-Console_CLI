#include "../fileOperations/fileProcessing.h"
#include "../cipher_algorithms/ICipher.h"
#include "../cipher_algorithms/rc4.h"
#include "../cipher_algorithms/xor.h"
#include "../cipher_algorithms/xtea.h"
#include <memory>
#include "interactiveMenu.h"
#include <iostream>

void interactiveMenu:: userFileNameAndKeyInput (){ // ввод путей к файлам и ключа шифрования
    std::cin.ignore(10000, '\n');
    std::cout << "What file needs to be opened?\n";
    getline (std::cin, fileNameRead);
    std::cout << "File name to write to?\n";
    getline (std::cin, fileNameWrite);
    std::cout << "Enter KEY string:\n";
    getline (std::cin, keyString);
}

void interactiveMenu::userChoiceInput (){ //ввод пункта меню юзером
    std::cin.clear();
    std::cin >> choice;
    while (std::cin.fail()){ //валидация ввода команды меню
        std::cout << "Wrong input! Try harder!\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cin >> choice;
    }
}

void interactiveMenu::userXTEAChoice (){ //ввод метода работы xtea шифр, дешифр
    std::cout << "Crypt or decrypt?[1/2]\n";
    std::cin >> xteaChoice;

    while (std::cin.fail()){ //валидация ввода команды меню
        std::cout << "Wrong input! Try harder!\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cin >> xteaChoice;
    }
}

bool interactiveMenu:: run (){
    fileProcessing fileOperations;
    std::unique_ptr<ICipher> cipher;
    do{
        std::cout << "Which algorythm? XOR [1], RC4[2], XTEA[3]. Generate key string[4] or close[0]?\n"
                     "===For XTEA encryption use 16 bytes length key ONLY! Otherwise the key will be generated automatically!===\n";
        userChoiceInput (); //ввод выбора подпункта меню

        if ((choice == 1) || (choice == 2) || (choice == 3)){ //если юзер выбрал один из алгоритмов
            if (choice == 3)
                userXTEAChoice();
            userFileNameAndKeyInput (); //юзерские вхдодные данные с флагом. при хтеа на шифрацию ключ генерим сами

            if ((xteaChoice == 1) && (keyString.length () != 16)){ //если юзер выбрал xtea на шифрование, проверяем строку чтобы она была ровно 16 символов
                keyString = cipher->generateKey();
                std::cout << "Your XTEA key is " << keyString << std::endl;
            }

            if (fileOperations.readFile(fileNameRead) == false){
                std::cout << "File doesnt exist! Or reading error has accured!" << std::endl;
                continue;
            }
        }
            switch (choice){
                case 0: std::cout << "Exit"; return true;
                case 1:
                    cipher = std::make_unique<xor_h>();
                    break;
                case 2:
                    cipher = std::make_unique<rc4>();
                    break;
                case 3:
                    cipher = std::make_unique<xtea>();
                    break;
                case 4:
                    std::cout << "Your generated key is " << cipher->generateKey() << "\n"; //вывод сгенерированного 16 байтного ключа
                    continue;
                default: std::cout << "Wrong command!" << std::endl; continue;
            }

        if (cipher) {
            if (choice == 3 && xteaChoice == 2) {
                if (keyString.length() != 16){
                    std::cerr << "XTEA key must be 16 characters long!\n";
                    continue;
                }
                else
                    cipher->decrypt(fileOperations.sendBuffer(), keyString);
            } else {
                cipher->encrypt(fileOperations.sendBuffer(), keyString);
            }
        }

        if (fileOperations.writeFile(fileNameWrite) == false){
            std::cerr << "Writting error has accured!" << std::endl;
            return false;
        }
        std::cout << "===DONE!===" << std::endl;
    }
    while (choice); // пока не введен 0 что равно выходу из проги
    return true;
}
