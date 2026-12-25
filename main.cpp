#include "ui/interactiveMenu.h"
#include "ui/cliMenu.h"

#include <string>
#include <vector>
#include <iostream>

int main(int argc, char* argv[])
{
    if (argc == 1){
        interactiveMenu menu; //меню с интерактивом, в аргументе лишь имя исп. файла
        menu.run ();
        return 0;
    }
    if (((argc > 1) && (argc == 5)) || ((argc == 2) && (std::string (argv[1]) == "getkey"))  ){ //консольный ввод данных (без интерактивки) и аргументов ровно 4
        cliMenu commandMenu;
        commandMenu.cliRun (std::vector<std::string> (argv + 1, argc + argv));
        return 0;
    }
    else{
        std::cerr << "===Console menu input:===\n[xor]/[rc4]/[xtea1]/[xtea2] [\"key\"] [\"fileNameRead\"] [\"fileNameWrite\"]\n"
                     "===For XTEA encryption use 16 bytes length key ONLY! Otherwise the will be generated automatically!===\n";
        std::cerr << "===Or=== [getkey] to generate 16 bytes key";
        return 1;
    }
}
