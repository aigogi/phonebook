#pragma once
#include <memory>
#include <string>
#include <vector>
#include "Contact.h"
#include "IContactStorage.h"

enum class SortField { LastName, FirstName, MiddleName, Address, Email, BirthDate };

// Условия поиска. Пустое поле не учитывается; контакт должен подойти
// под ВСЕ заполненные поля.
struct SearchCriteria {
    std::string lastName, firstName, middleName, address, email, phone;
    bool empty() const;
};

class PhoneBook {
public:
    explicit PhoneBook(std::unique_ptr<IContactStorage> storage);

    const std::vector<Contact>& contacts() const { return contacts_; }
    size_t size() const { return contacts_.size(); }

    void add(const Contact& c);
    void remove(size_t index);
    void update(size_t index, const Contact& c);

    void sortBy(SortField field, bool ascending = true);

    // Возвращает индексы подходящих контактов
    std::vector<size_t> search(const SearchCriteria& criteria) const;

private:
    void persist();

    std::unique_ptr<IContactStorage> storage_;
    std::vector<Contact> contacts_;
};