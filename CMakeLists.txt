cmake_minimum_required(VERSION 3.16)

project(Ciphers_Console_CLI LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(untitled
    ui/cliMenu.cpp
    ui/cliMenu.h
    ui/interactiveMenu.cpp
    ui/interactiveMenu.h

    cipher_algorithms/ICipher.h
    cipher_algorithms/ICipher.cpp
    cipher_algorithms/rc4.cpp
    cipher_algorithms/rc4.h
    cipher_algorithms/xor.cpp
    cipher_algorithms/xor.h
    cipher_algorithms/xtea.cpp
    cipher_algorithms/xtea.h


    fileOperations/fileProcessing.cpp
    fileOperations/fileProcessing.h
    main.cpp)

include(GNUInstallDirs)
install(TARGETS untitled
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
