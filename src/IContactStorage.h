#pragma once
#include <vector>
#include "Contact.h"

// Интерфейс хранилища. Всё, что умеет хранить контакты, обязано
// реализовать эти два метода. "= 0" делает методы чисто виртуальными,
// то есть создать объект IContactStorage нельзя, только наследника.
class IContactStorage {
public:
    virtual ~IContactStorage() = default;   // виртуальный деструктор обязателен

    virtual std::vector<Contact> load() = 0;
    virtual void save(const std::vector<Contact>& contacts) = 0;
};