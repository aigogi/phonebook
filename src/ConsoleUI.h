#pragma once
#include <functional>
#include <optional>
#include <string>
#include <vector>
#include "PhoneBook.h"

class ConsoleUI {
public:
    explicit ConsoleUI(PhoneBook& book);
    void run();

private:
    void printMenu() const;
    void printContacts(const std::vector<size_t>& indices) const;
    void printAll() const;

    void addContact();
    void editContact();
    void removeContact();
    void sortContacts();
    void searchContacts();

    std::string readLine(const std::string& prompt) const;
    std::optional<size_t> readIndex(const std::string& prompt) const;
    bool askYesNo(const std::string& prompt) const;

    // Спрашивает поле, пока не введено корректное значение.
    // editing: пустой ввод = оставить как есть; "-" очищает необязательное поле.
    void askField(const std::string& label,
                  const std::function<void(const std::string&)>& setter,
                  bool editing, bool optional) const;
    void askOnePhone(Contact& c) const;
    void askPhones(Contact& c, bool editing) const;

    PhoneBook& book_;
};