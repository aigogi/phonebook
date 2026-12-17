#include "FileStorage.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {

std::string escape(const std::string& s) {
    std::string out;
    for (char c : s) {
        if (c == '\\')      out += "\\\\";
        else if (c == '\t') out += "\\t";
        else if (c == '\n') out += "\\n";
        else                out += c;
    }
    return out;
}

std::string unescape(const std::string& s) {
    std::string out;
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '\\' && i + 1 < s.size()) {
            char n = s[++i];
            out += (n == 't') ? '\t' : (n == 'n') ? '\n' : n;
        } else {
            out += s[i];
        }
    }
    return out;
}

std::vector<std::string> split(const std::string& s, char sep) {
    std::vector<std::string> parts;
    std::string cur;
    for (char c : s) {
        if (c == sep) { parts.push_back(cur); cur.clear(); }
        else cur += c;
    }
    parts.push_back(cur);
    return parts;
}

} // namespace

FileStorage::FileStorage(std::string path) : path_(std::move(path)) {}

std::vector<Contact> FileStorage::load() {
    std::vector<Contact> result;
    std::ifstream in(path_);
    if (!in) return result;            // файла ещё нет: справочник пуст

    std::string line;
    int lineNo = 0;
    while (std::getline(in, line)) {
        ++lineNo;
        if (line.empty()) continue;
        auto f = split(line, '\t');
        if (f.size() != 7) {
            std::cerr << "Строка " << lineNo << " пропущена: неверный формат\n";
            continue;
        }
        try {
            Contact c;
            c.setLastName(unescape(f[0]));
            c.setFirstName(unescape(f[1]));
            c.setMiddleName(unescape(f[2]));
            c.setAddress(unescape(f[3]));
            c.setEmail(unescape(f[4]));
            c.setBirthDate(f[5]);
            if (!f[6].empty()) {
                for (const auto& p : split(f[6], ';')) {
                    auto kv = split(p, ':');
                    if (kv.size() != 2) throw std::invalid_argument("телефон");
                    c.addPhone(phoneTypeFromString(kv[0]), kv[1]);
                }
            }
            result.push_back(c);
        } catch (const std::exception& e) {
            std::cerr << "Строка " << lineNo << " пропущена: " << e.what() << "\n";
        }
    }
    return result;
}

void FileStorage::save(const std::vector<Contact>& contacts) {
    std::ofstream out(path_, std::ios::trunc);
    if (!out) throw std::runtime_error("Не удалось открыть файл для записи: " + path_);

    for (const auto& c : contacts) {
        out << escape(c.lastName()) << '\t'
            << escape(c.firstName()) << '\t'
            << escape(c.middleName()) << '\t'
            << escape(c.address()) << '\t'
            << escape(c.email()) << '\t'
            << (c.birthDate() ? c.birthDate()->toString() : "") << '\t';
        bool first = true;
        for (const auto& p : c.phones()) {
            if (!first) out << ';';
            out << phoneTypeToString(p.type) << ':' << p.number;
            first = false;
        }
        out << '\n';
    }
}