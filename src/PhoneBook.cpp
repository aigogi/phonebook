
#include "PhoneBook.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

#include "TextUtil.h"
#include "Validator.h"

namespace {

bool contains(const std::string& haystack, const std::string& needle) {
    std::string n = Validator::trim(needle);

    if (n.empty()) {
        return true;
    }

    return toLowerUtf8(haystack).find(toLowerUtf8(n))
        != std::string::npos;
}

std::string textKey(const Contact& c, SortField field) {
    switch (field) {
        case SortField::LastName:
            return toLowerUtf8(c.lastName());

        case SortField::FirstName:
            return toLowerUtf8(c.firstName());

        case SortField::MiddleName:
            return toLowerUtf8(c.middleName());

        case SortField::Address:
            return toLowerUtf8(c.address());

        case SortField::Email:
            return toLowerUtf8(c.email());

        default:
            return "";
    }
}

long dateKey(const Contact& c) {
    if (!c.birthDate()) {
        return 0;
    }

    const Date& d = *c.birthDate();

    return d.year() * 10000L
        + d.month() * 100
        + d.day();
}

} // namespace

bool SearchCriteria::empty() const {
    for (const auto* field : {
        &lastName,
        &firstName,
        &middleName,
        &address,
        &email,
        &phone
    }) {
        if (!Validator::trim(*field).empty()) {
            return false;
        }
    }

    return true;
}

PhoneBook::PhoneBook(std::unique_ptr<IContactStorage> storage)
    : storage_(std::move(storage)) {

    if (!storage_) {
        throw std::invalid_argument("Не задано хранилище контактов");
    }

    contacts_ = storage_->load();
}

void PhoneBook::persist() {
    storage_->save(contacts_);
}

void PhoneBook::add(const Contact& c) {
    if (!c.isComplete()) {
        throw std::invalid_argument(
            "Не заполнены обязательные поля"
        );
    }

    contacts_.push_back(c);

    try {
        persist();
    } catch (...) {
        contacts_.pop_back();
        throw;
    }
}

void PhoneBook::remove(size_t index) {
    if (index >= contacts_.size()) {
        throw std::out_of_range(
            "Нет контакта с таким номером"
        );
    }

    Contact oldContact = contacts_[index];

    contacts_.erase(contacts_.begin() + index);

    try {
        persist();
    } catch (...) {
        contacts_.insert(
            contacts_.begin() + index,
            std::move(oldContact)
        );

        throw;
    }
}

void PhoneBook::update(size_t index, const Contact& c) {
    if (index >= contacts_.size()) {
        throw std::out_of_range(
            "Нет контакта с таким номером"
        );
    }

    if (!c.isComplete()) {
        throw std::invalid_argument(
            "Не заполнены обязательные поля"
        );
    }

    Contact oldContact = contacts_[index];

    contacts_[index] = c;

    try {
        persist();
    } catch (...) {
        contacts_[index] = std::move(oldContact);
        throw;
    }
}

void PhoneBook::sortBy(SortField field, bool ascending) {
    std::vector<Contact> oldContacts = contacts_;

    std::stable_sort(
        contacts_.begin(),
        contacts_.end(),
        [&](const Contact& a, const Contact& b) {

            if (field == SortField::BirthDate) {
                bool aHasDate = a.birthDate().has_value();
                bool bHasDate = b.birthDate().has_value();

                if (aHasDate != bHasDate) {
                    return aHasDate;
                }

                if (!aHasDate) {
                    return false;
                }

                long x = dateKey(a);
                long y = dateKey(b);

                return ascending ? x < y : x > y;
            }

            std::string x = textKey(a, field);
            std::string y = textKey(b, field);

            return ascending ? x < y : x > y;
        }
    );

    try {
        persist();
    } catch (...) {
        contacts_ = std::move(oldContacts);
        throw;
    }
}

std::vector<size_t> PhoneBook::search(
    const SearchCriteria& criteria
) const {

    std::vector<size_t> result;

    for (size_t i = 0; i < contacts_.size(); ++i) {
        const Contact& c = contacts_[i];

        bool matches =
            contains(c.lastName(), criteria.lastName)
            && contains(c.firstName(), criteria.firstName)
            && contains(c.middleName(), criteria.middleName)
            && contains(c.address(), criteria.address)
            && contains(c.email(), criteria.email);

        if (matches && !Validator::trim(criteria.phone).empty()) {
            matches = std::any_of(
                c.phones().begin(),
                c.phones().end(),
                [&](const PhoneNumber& phone) {
                    return contains(phone.number, criteria.phone);
                }
            );
        }

        if (matches) {
            result.push_back(i);
        }
    }

    return result;
}
