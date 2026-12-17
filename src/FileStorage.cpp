
#include "FileStorage.h"

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

std::string escape(const std::string& s) {
    std::string out;

    for (char c : s) {
        if (c == '\\') {
            out += "\\\\";
        } else if (c == '\t') {
            out += "\\t";
        } else if (c == '\n') {
            out += "\\n";
        } else {
            out += c;
        }
    }

    return out;
}

std::string unescape(const std::string& s) {
    std::string out;

    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '\\' && i + 1 < s.size()) {
            char next = s[i + 1];

            if (next == 't') {
                out += '\t';
                ++i;
            } else if (next == 'n') {
                out += '\n';
                ++i;
            } else if (next == '\\') {
                out += '\\';
                ++i;
            } else {
                out += '\\';
            }
        } else {
            out += s[i];
        }
    }

    return out;
}

std::vector<std::string> split(const std::string& s, char separator) {
    std::vector<std::string> parts;
    std::string current;

    for (char c : s) {
        if (c == separator) {
            parts.push_back(current);
            current.clear();
        } else {
            current += c;
        }
    }

    parts.push_back(current);

    return parts;
}

} // namespace

FileStorage::FileStorage(std::string path)
    : path_(std::move(path)) {}

std::vector<Contact> FileStorage::load() {
    std::vector<Contact> result;

    std::ifstream in(path_);

    if (!in) {
        std::error_code error;

        bool exists = std::filesystem::exists(path_, error);

        if (error) {
            throw std::runtime_error(
                "Не удалось проверить файл: " + path_
            );
        }

        if (!exists) {
            return result;
        }

        throw std::runtime_error(
            "Не удалось открыть файл: " + path_
        );
    }

    std::string line;
    int lineNo = 0;

    while (std::getline(in, line)) {
        ++lineNo;

        if (line.empty()) {
            continue;
        }

        auto fields = split(line, '\t');

        if (fields.size() != 7) {
            std::cerr
                << "Строка " << lineNo
                << " пропущена: неверный формат\n";

            continue;
        }

        try {
            Contact contact;

            contact.setLastName(unescape(fields[0]));
            contact.setFirstName(unescape(fields[1]));
            contact.setMiddleName(unescape(fields[2]));
            contact.setAddress(unescape(fields[3]));
            contact.setEmail(unescape(fields[4]));
            contact.setBirthDate(fields[5]);

            if (!fields[6].empty()) {
                for (const auto& phone : split(fields[6], ';')) {
                    auto parts = split(phone, ':');

                    if (parts.size() != 2) {
                        throw std::invalid_argument(
                            "Неверный формат телефона"
                        );
                    }

                    PhoneType type = phoneTypeFromString(parts[0]);

                    contact.addPhone(type, parts[1]);
                }
            }

            if (!contact.isComplete()) {
                throw std::invalid_argument(
                    "Не заполнены обязательные поля"
                );
            }

            result.push_back(contact);

        } catch (const std::exception& e) {
            std::cerr
                << "Строка " << lineNo
                << " пропущена: " << e.what() << '\n';
        }
    }

    if (in.bad()) {
        throw std::runtime_error(
            "Ошибка чтения файла: " + path_
        );
    }

    return result;
}

void FileStorage::save(const std::vector<Contact>& contacts) {
    const std::string tempPath = path_ + ".tmp";

    {
        std::ofstream out(tempPath, std::ios::trunc);

        if (!out) {
            throw std::runtime_error(
                "Не удалось открыть временный файл: " + tempPath
            );
        }

        for (const auto& contact : contacts) {
            out << escape(contact.lastName()) << '\t'
                << escape(contact.firstName()) << '\t'
                << escape(contact.middleName()) << '\t'
                << escape(contact.address()) << '\t'
                << escape(contact.email()) << '\t'
                << (contact.birthDate()
                    ? contact.birthDate()->toString()
                    : "")
                << '\t';

            bool first = true;

            for (const auto& phone : contact.phones()) {
                if (!first) {
                    out << ';';
                }

                out << phoneTypeToString(phone.type)
                    << ':' << phone.number;

                first = false;
            }

            out << '\n';
        }

        out.flush();

        if (!out) {
            out.close();
            std::remove(tempPath.c_str());

            throw std::runtime_error(
                "Ошибка записи временного файла"
            );
        }

        out.close();

        if (!out) {
            std::remove(tempPath.c_str());

            throw std::runtime_error(
                "Ошибка закрытия временного файла"
            );
        }
    }

    // Переименовываем временный файл только после успешной записи.
    // На macOS rename заменяет существующий файл назначения.
    if (std::rename(tempPath.c_str(), path_.c_str()) != 0) {
        std::remove(tempPath.c_str());

        throw std::runtime_error(
            "Не удалось заменить файл справочника: " + path_
        );
    }
}
