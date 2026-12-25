#ifndef CLIMENU_H
#define CLIMENU_H

#include <string>
#include <vector>

class cliMenu{
private:
    std::string algorythmName = "", fileNameRead = "", fileNameWrite = "", key = ""; //1 шифр, 2 дешифр у хтеа

public:
    bool commandLineParser (const std::vector<std::string>& commandLine);
    bool dataValidation (); //проверка валидации введенных данных с консоли
    bool cliRun (const std::vector<std::string>& commandLine);
    bool setPrintGeneratedKey ();
};

#endif // CLIMENU_H
