#pragma once
#include <optional>
#include <string>
#include "Date.h"

class Validator {
public:
    static std::string trim(const std::string& s);

    // ФИО: после trim должны начинаться с буквы, не кончаться дефисом
    static bool isValidName(const std::string& trimmed);

    static bool isValidPhone(const std::string& s);

    // удаляет ВСЕ пробелы (в том числе вокруг @)
    static std::string normalizeEmail(const std::string& s);
    static bool isValidEmail(const std::string& normalized);

    // принимает "ДД.ММ.ГГГГ", возвращает дату, только если она корректна и в прошлом
    static std::optional<Date> parseBirthDate(const std::string& s);

private:
    static std::wstring toWide(const std::string& utf8);
};