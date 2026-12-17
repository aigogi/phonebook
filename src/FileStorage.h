#pragma once
#include <string>
#include "IContactStorage.h"

class FileStorage : public IContactStorage {
public:
    explicit FileStorage(std::string path);

    std::vector<Contact> load() override;
    void save(const std::vector<Contact>& contacts) override;

private:
    std::string path_;
};