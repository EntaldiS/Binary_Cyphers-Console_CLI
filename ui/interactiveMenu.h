#ifndef INTERACTIVEMENU_H
#define INTERACTIVEMENU_H

#include <string>

class interactiveMenu{
private:
    std::string fileNameWrite = "", fileNameRead = "", keyString = ""; //имя файла и ключ
    unsigned short int choice = 0, xteaChoice = 0; // выбор юзера в меню
    void userChoiceInput();
    void userXTEAChoice ();
    void userFileNameAndKeyInput (); // пользовательский ввод

public:
    bool run (); // логика интерактивного меню
};

#endif // INTERACTIVEMENU_H
