#include "ConsoleUI.h"
#include <iostream>
#include <stdexcept>
#include "TextUtil.h"
#include "Validator.h"

namespace {

// Бросается, когда ввод закончился (Ctrl+D)
struct InputClosed {};

std::string phoneTypeRu(PhoneType t) {
    switch (t) {
        case PhoneType::Work:    return "рабочий";
        case PhoneType::Home:    return "домашний";
        case PhoneType::Service: return "служебный";
    }
    return "";
}

} // namespace

ConsoleUI::ConsoleUI(PhoneBook& book) : book_(book) {}

void ConsoleUI::run() {
    try {
        while (true) {
            printMenu();
            std::string choice = Validator::trim(readLine("Выберите пункт: "));
            try {
                if (choice == "1")      printAll();
                else if (choice == "2") addContact();
                else if (choice == "3") editContact();
                else if (choice == "4") removeContact();
                else if (choice == "5") sortContacts();
                else if (choice == "6") searchContacts();
                else if (choice == "0") return;
                else std::cout << "Нет такого пункта.\n";
            } catch (const std::exception& e) {
                std::cout << "Ошибка: " << e.what() << "\n";
            }
        }
    } catch (const InputClosed&) {
        std::cout << "\n";
    }
}

void ConsoleUI::printMenu() const {
    std::cout << "\n=== Телефонный справочник ===\n"
                 "1 - Показать все контакты\n"
                 "2 - Добавить контакт\n"
                 "3 - Редактировать контакт\n"
                 "4 - Удалить контакт\n"
                 "5 - Сортировать\n"
                 "6 - Поиск\n"
                 "0 - Выход\n";
}

std::string ConsoleUI::readLine(const std::string& prompt) const {
    std::cout << prompt << std::flush;
    std::string line;
    if (!std::getline(std::cin, line)) throw InputClosed{};
    return line;
}

std::optional<size_t> ConsoleUI::readIndex(const std::string& prompt) const {
    std::string s = Validator::trim(readLine(prompt));
    if (s.empty() || s.size() > 9 || s.find_first_not_of("0123456789") != std::string::npos)
        return std::nullopt;
    size_t n = std::stoul(s);
    if (n < 1 || n > book_.size()) return std::nullopt;
    return n - 1;
}

bool ConsoleUI::askYesNo(const std::string& prompt) const {
    std::string s = toLowerUtf8(Validator::trim(readLine(prompt)));
    return s == "y" || s == "yes" || s == "д" || s == "да";
}

void ConsoleUI::printContacts(const std::vector<size_t>& indices) const {
    if (indices.empty()) {
        std::cout << "Ничего не найдено.\n";
        return;
    }
    for (size_t i : indices) {
        const Contact& c = book_.contacts()[i];
        std::cout << i + 1 << ") " << c.lastName() << " " << c.firstName();
        if (!c.middleName().empty()) std::cout << " " << c.middleName();
        std::cout << "\n";
        if (!c.address().empty()) std::cout << "   Адрес: " << c.address() << "\n";
        std::cout << "   Email: " << c.email() << "\n";
        if (c.birthDate()) std::cout << "   Дата рождения: " << c.birthDate()->toString() << "\n";
        std::cout << "   Телефоны:\n";
        for (const auto& p : c.phones())
            std::cout << "      " << phoneTypeRu(p.type) << ": " << p.number << "\n";
    }
}

void ConsoleUI::printAll() const {
    if (book_.size() == 0) {
        std::cout << "Справочник пуст.\n";
        return;
    }
    std::vector<size_t> all;
    for (size_t i = 0; i < book_.size(); ++i) all.push_back(i);
    printContacts(all);
}

void ConsoleUI::askField(const std::string& label,
                         const std::function<void(const std::string&)>& setter,
                         bool editing, bool optional) const {
    while (true) {
        std::string v = readLine(label + ": ");
        if (editing && v.empty()) return;
        if (editing && optional && Validator::trim(v) == "-") v = "";
        try {
            setter(v);
            return;
        } catch (const std::invalid_argument& e) {
            std::cout << "  " << e.what() << ". Попробуйте ещё раз.\n";
        }
    }
}

void ConsoleUI::askOnePhone(Contact& c) const {
    PhoneType type = PhoneType::Work;
    while (true) {
        std::string t = Validator::trim(
            readLine("Тип номера (1 - рабочий, 2 - домашний, 3 - служебный): "));
        if (t == "1")      { type = PhoneType::Work;    break; }
        else if (t == "2") { type = PhoneType::Home;    break; }
        else if (t == "3") { type = PhoneType::Service; break; }
        std::cout << "  Введите 1, 2 или 3.\n";
    }
    askField("Номер (например +7(812)123-45-67)*",
             [&](const std::string& v) { c.addPhone(type, v); }, false, false);
}

void ConsoleUI::askPhones(Contact& c, bool editing) const {
    if (!editing) {
        askOnePhone(c);  // минимум один номер обязателен
        while (askYesNo("Добавить ещё номер? (y/n): ")) askOnePhone(c);
        return;
    }
    while (true) {
        std::cout << "Телефоны:\n";
        for (size_t i = 0; i < c.phones().size(); ++i)
            std::cout << "  " << i + 1 << ") " << phoneTypeRu(c.phones()[i].type)
                      << ": " << c.phones()[i].number << "\n";
        std::string a = Validator::trim(readLine("a - добавить, d - удалить, Enter - готово: "));
        if (a.empty()) return;
        if (a == "a") {
            askOnePhone(c);
        } else if (a == "d") {
            if (c.phones().size() <= 1) {
                std::cout << "  Нельзя удалить единственный номер.\n";
                continue;
            }
            std::string n = Validator::trim(readLine("  Номер телефона для удаления: "));
            if (n.empty() || n.size() > 9 || n.find_first_not_of("0123456789") != std::string::npos
                || std::stoul(n) < 1 || std::stoul(n) > c.phones().size()) {
                std::cout << "  Неверный номер.\n";
                continue;
            }
            c.removePhone(std::stoul(n) - 1);
        }
    }
}

void ConsoleUI::addContact() {
    Contact c;
    std::cout << "Новый контакт (* - обязательные поля)\n";
    askField("Фамилия*", [&](const std::string& v) { c.setLastName(v); }, false, false);
    askField("Имя*", [&](const std::string& v) { c.setFirstName(v); }, false, false);
    askField("Отчество", [&](const std::string& v) { c.setMiddleName(v); }, false, true);
    askField("Адрес", [&](const std::string& v) { c.setAddress(v); }, false, true);
    askField("Email*", [&](const std::string& v) { c.setEmail(v); }, false, false);
    askField("Дата рождения (ДД.ММ.ГГГГ)", [&](const std::string& v) { c.setBirthDate(v); }, false, true);
    askPhones(c, false);
    book_.add(c);
    std::cout << "Контакт добавлен.\n";
}

void ConsoleUI::editContact() {
    if (book_.size() == 0) {
        std::cout << "Справочник пуст.\n";
        return;
    }
    printAll();
    auto idx = readIndex("Номер контакта для редактирования: ");
    if (!idx) {
        std::cout << "Неверный номер.\n";
        return;
    }
    Contact c = book_.contacts()[*idx];  // правим копию
    std::cout << "Enter - оставить без изменений, \"-\" - очистить необязательное поле\n";
    askField("Фамилия [" + c.lastName() + "]", [&](const std::string& v) { c.setLastName(v); }, true, false);
    askField("Имя [" + c.firstName() + "]", [&](const std::string& v) { c.setFirstName(v); }, true, false);
    askField("Отчество [" + c.middleName() + "]", [&](const std::string& v) { c.setMiddleName(v); }, true, true);
    askField("Адрес [" + c.address() + "]", [&](const std::string& v) { c.setAddress(v); }, true, true);
    askField("Email [" + c.email() + "]", [&](const std::string& v) { c.setEmail(v); }, true, false);
    askField("Дата рождения [" + (c.birthDate() ? c.birthDate()->toString() : std::string("нет")) + "]",
             [&](const std::string& v) { c.setBirthDate(v); }, true, true);
    askPhones(c, true);
    book_.update(*idx, c);
    std::cout << "Контакт обновлён.\n";
}

void ConsoleUI::removeContact() {
    if (book_.size() == 0) {
        std::cout << "Справочник пуст.\n";
        return;
    }
    printAll();
    auto idx = readIndex("Номер контакта для удаления: ");
    if (!idx) {
        std::cout << "Неверный номер.\n";
        return;
    }
    if (askYesNo("Точно удалить? (y/n): ")) {
        book_.remove(*idx);
        std::cout << "Контакт удалён.\n";
    }
}

void ConsoleUI::sortContacts() {
    std::cout << "Сортировать по: 1 - фамилии, 2 - имени, 3 - отчеству, "
                 "4 - адресу, 5 - email, 6 - дате рождения\n";
    std::string s = Validator::trim(readLine("Поле: "));
    SortField f;
    if (s == "1")      f = SortField::LastName;
    else if (s == "2") f = SortField::FirstName;
    else if (s == "3") f = SortField::MiddleName;
    else if (s == "4") f = SortField::Address;
    else if (s == "5") f = SortField::Email;
    else if (s == "6") f = SortField::BirthDate;
    else {
        std::cout << "Неверный пункт.\n";
        return;
    }
    bool asc = Validator::trim(readLine("Порядок (1 - по возрастанию, 2 - по убыванию): ")) != "2";
    book_.sortBy(f, asc);
    printAll();
}

void ConsoleUI::searchContacts() {
    std::cout << "Введите условия поиска. Пустое поле не учитывается, достаточно части слова,\n"
                 "регистр не важен. Контакт должен подойти под все введённые поля.\n";
    SearchCriteria cr;
    cr.lastName   = readLine("Фамилия: ");
    cr.firstName  = readLine("Имя: ");
    cr.middleName = readLine("Отчество: ");
    cr.address    = readLine("Адрес: ");
    cr.email      = readLine("Email: ");
    cr.phone      = readLine("Телефон: ");
    if (cr.empty()) {
        std::cout << "Не введено ни одного условия.\n";
        return;
    }
    printContacts(book_.search(cr));
}