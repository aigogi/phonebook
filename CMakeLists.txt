cmake_minimum_required(VERSION 3.16)
project(phonebook LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(phonebook
    src/main.cpp
    src/Date.cpp
    src/Validator.cpp
    src/Contact.cpp
    src/FileStorage.cpp
    src/TextUtil.cpp
    src/PhoneBook.cpp
    src/ConsoleUI.cpp
)