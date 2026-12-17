
cmake_minimum_required(VERSION 3.16)

project(phonebook LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)

add_executable(phonebook
    src/main.cpp

    src/MainWindow.h
    src/MainWindow.cpp

    src/ContactTableModel.h
    src/ContactTableModel.cpp

    src/ContactDialog.h
    src/ContactDialog.cpp

    src/PostgresStorage.h
    src/PostgresStorage.cpp

    src/Date.cpp
    src/Validator.cpp
    src/Contact.cpp
    src/FileStorage.cpp
    src/TextUtil.cpp
    src/PhoneBook.cpp
    src/ConsoleUI.cpp
)

target_link_libraries(phonebook
    PRIVATE
    Qt6::Widgets
    Qt6::Sql
)
