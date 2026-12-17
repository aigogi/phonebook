#include <iostream>
#include <memory>
#include "FileStorage.h"

int main() {
    // Работаем через интерфейс, а не через конкретный класс
    std::unique_ptr<IContactStorage> storage =
        std::make_unique<FileStorage>("contacts_test.txt");

    Contact c;
    c.setLastName("  Иванов ");
    c.setFirstName("Анна-Мария");
    c.setMiddleName("");
    c.setAddress("СПб, Невский пр., 1");
    c.setEmail(" anna @ mail.ru ");
    c.setBirthDate("29.02.2000");
    c.addPhone(PhoneType::Work, "+7(812)123-45-67");
    c.addPhone(PhoneType::Home, "88121234567");

    storage->save({c});
    std::cout << "Сохранено. Загружаем обратно...\n";

    auto loaded = storage->load();
    for (const auto& x : loaded) {
        std::cout << x.lastName() << " " << x.firstName() << ", "
                  << x.email() << ", "
                  << (x.birthDate() ? x.birthDate()->toString() : "-") << "\n";
        for (const auto& p : x.phones())
            std::cout << "  " << phoneTypeToString(p.type) << ": " << p.number << "\n";
    }
    return 0;
}