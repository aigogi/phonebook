#include <iostream>
#include "Validator.h"

static void check(const char* label, bool got, bool expected) {
    std::cout << (got == expected ? "OK   " : "FAIL ") << label << "\n";
}

int main() {
    // Имена
    check("Иван", Validator::isValidName("Иван"), true);
    check("Анна-Мария", Validator::isValidName("Анна-Мария"), true);
    check("Иван Иванович 2", Validator::isValidName("Иван Иванович 2"), true);
    check("-Иван", Validator::isValidName("-Иван"), false);
    check("Иван-", Validator::isValidName("Иван-"), false);
    check("1Иван", Validator::isValidName("1Иван"), false);
    check("Ив@н", Validator::isValidName("Ив@н"), false);

    // Телефоны (все 6 форматов из условия + плохие)
    for (const char* p : {"+78121234567", "88121234567", "+7(812)1234567",
                          "8(812)1234567", "+7(812)123-45-67", "8(812)123-45-67"})
        check(p, Validator::isValidPhone(p), true);
    check("12345", Validator::isValidPhone("12345"), false);
    check("+7(812)123-4567", Validator::isValidPhone("+7(812)123-4567"), false);

    // Email
    check("user1@mail.ru", Validator::isValidEmail("user1@mail.ru"), true);
    check("'  user @ mail.ru  ' после очистки",
          Validator::isValidEmail(Validator::normalizeEmail("  user @ mail.ru  ")), true);
    check("user@", Validator::isValidEmail("user@"), false);
    check("юзер@mail.ru", Validator::isValidEmail("юзер@mail.ru"), false);

    // Даты
    check("29.02.2000 (високосный)", Validator::parseBirthDate("29.02.2000").has_value(), true);
    check("29.02.2001", Validator::parseBirthDate("29.02.2001").has_value(), false);
    check("29.02.1900 (не високосный)", Validator::parseBirthDate("29.02.1900").has_value(), false);
    check("31.04.2000", Validator::parseBirthDate("31.04.2000").has_value(), false);
    check("15.13.2000", Validator::parseBirthDate("15.13.2000").has_value(), false);
    check("01.01.2999 (будущее)", Validator::parseBirthDate("01.01.2999").has_value(), false);
    return 0;
}