#include "Contact.h"
#include <stdexcept>
#include "Validator.h"

static std::string checkedName(const std::string& raw, const char* field) {
    std::string v = Validator::trim(raw);
    if (!Validator::isValidName(v))
        throw std::invalid_argument(std::string("Некорректное поле: ") + field);
    return v;
}

void Contact::setFirstName(const std::string& v) { firstName_ = checkedName(v, "имя"); }
void Contact::setLastName(const std::string& v)  { lastName_ = checkedName(v, "фамилия"); }

void Contact::setMiddleName(const std::string& v) {
    middleName_ = Validator::trim(v).empty() ? "" : checkedName(v, "отчество");
}

void Contact::setAddress(const std::string& v) { address_ = Validator::trim(v); }

void Contact::setEmail(const std::string& v) {
    std::string e = Validator::normalizeEmail(v);
    if (!Validator::isValidEmail(e))
        throw std::invalid_argument("Некорректное поле: email");
    email_ = e;
}

void Contact::setBirthDate(const std::string& v) {
    if (Validator::trim(v).empty()) { birthDate_.reset(); return; }
    auto d = Validator::parseBirthDate(v);
    if (!d) throw std::invalid_argument("Некорректное поле: дата рождения");
    birthDate_ = d;
}

void Contact::addPhone(PhoneType type, const std::string& number) {
    std::string n = Validator::trim(number);
    if (!Validator::isValidPhone(n))
        throw std::invalid_argument("Некорректное поле: телефон");
    phones_.push_back({type, n});
}

void Contact::removePhone(size_t index) {
    if (index < phones_.size()) phones_.erase(phones_.begin() + index);
}

bool Contact::isComplete() const {
    return !firstName_.empty() && !lastName_.empty()
        && !email_.empty() && !phones_.empty();
}