#include <memory>
#include <string>
#include "ConsoleUI.h"
#include "FileStorage.h"
#include "PhoneBook.h"

int main(int argc, char* argv[]) {
    // Путь к файлу можно передать аргументом, по умолчанию contacts.txt
    std::string path = (argc > 1) ? argv[1] : "contacts.txt";

    PhoneBook book(std::make_unique<FileStorage>(path));
    ConsoleUI ui(book);
    ui.run();
    return 0;
}