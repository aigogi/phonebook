#pragma once
#include <optional>
#include <string>
#include <vector>
#include "Date.h"
#include "PhoneNumber.h"

class Contact {
public:
    // Сеттеры проверяют данные и бросают std::invalid_argument при ошибке
    void setFirstName(const std::string& v);
    void setLastName(const std::string& v);
    void setMiddleName(const std::string& v);   // необязательное, можно ""
    void setAddress(const std::string& v);      // необязательное
    void setEmail(const std::string& v);
    void setBirthDate(const std::string& v);    // "" = не указана
    void addPhone(PhoneType type, const std::string& number);
    void removePhone(size_t index);

    const std::string& firstName() const { return firstName_; }
    const std::string& lastName() const { return lastName_; }
    const std::string& middleName() const { return middleName_; }
    const std::string& address() const { return address_; }
    const std::string& email() const { return email_; }
    const std::optional<Date>& birthDate() const { return birthDate_; }
    const std::vector<PhoneNumber>& phones() const { return phones_; }

    // Заполнены ли обязательные поля: имя, фамилия, email, минимум 1 номер
    bool isComplete() const;

private:
    std::string firstName_, lastName_, middleName_, address_, email_;
    std::optional<Date> birthDate_;
    std::vector<PhoneNumber> phones_;
};