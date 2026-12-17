#include "Validator.h"
#include <regex>

std::string Validator::trim(const std::string& s) {
    const char* ws = " \t\n\r";
    size_t b = s.find_first_not_of(ws);
    if (b == std::string::npos) return "";
    size_t e = s.find_last_not_of(ws);
    return s.substr(b, e - b + 1);
}

// std::regex не понимает русские буквы в UTF-8 (они занимают по 2 байта),
// поэтому переводим строку в wstring, где 1 символ = 1 элемент.
std::wstring Validator::toWide(const std::string& s) {
    std::wstring out;
    for (size_t i = 0; i < s.size();) {
        unsigned char c = s[i];
        char32_t cp;
        int len;
        if (c < 0x80)              { cp = c;        len = 1; }
        else if ((c >> 5) == 0x6)  { cp = c & 0x1F; len = 2; }
        else if ((c >> 4) == 0xE)  { cp = c & 0x0F; len = 3; }
        else if ((c >> 3) == 0x1E) { cp = c & 0x07; len = 4; }
        else                       { cp = c;        len = 1; }
        for (int k = 1; k < len && i + k < s.size(); ++k)
            cp = (cp << 6) | (s[i + k] & 0x3F);
        out.push_back(static_cast<wchar_t>(cp));
        i += len;
    }
    return out;
}

bool Validator::isValidName(const std::string& trimmed) {
    static const std::wregex re(
        L"^[A-Za-zА-Яа-яЁё]([A-Za-zА-Яа-яЁё0-9 -]*[A-Za-zА-Яа-яЁё0-9])?$");
    return std::regex_match(toWide(trimmed), re);
}

bool Validator::isValidPhone(const std::string& s) {
    static const std::regex re(
        R"(^(\+7|8)(\d{10}|\(\d{3}\)\d{7}|\(\d{3}\)\d{3}-\d{2}-\d{2})$)");
    return std::regex_match(s, re);
}

std::string Validator::normalizeEmail(const std::string& s) {
    std::string out;
    for (char c : s)
        if (c != ' ' && c != '\t' && c != '\n' && c != '\r') out += c;
    return out;
}

bool Validator::isValidEmail(const std::string& normalized) {
    static const std::regex re(R"(^[A-Za-z0-9]+@[A-Za-z0-9]+(\.[A-Za-z0-9]+)*$)");
    return std::regex_match(normalized, re);
}

std::optional<Date> Validator::parseBirthDate(const std::string& s) {
    static const std::regex re(R"(^(\d{1,2})\.(\d{1,2})\.(\d{4})$)");
    std::smatch m;
    std::string t = trim(s);
    if (!std::regex_match(t, m, re)) return std::nullopt;
    Date d(std::stoi(m[1]), std::stoi(m[2]), std::stoi(m[3]));
    if (!d.isValid() || !d.isInPast()) return std::nullopt;
    return d;
}