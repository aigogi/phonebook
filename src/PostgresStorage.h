
#pragma once

#include <QSqlDatabase>

#include <string>
#include <vector>

#include "IContactStorage.h"

class PostgresStorage : public IContactStorage {
public:
    PostgresStorage(
        const QString& host,
        int port,
        const QString& database,
        const QString& username,
        const QString& password
    );

    ~PostgresStorage() override;

    std::vector<Contact> load() override;
    void save(const std::vector<Contact>& contacts) override;

private:
    QSqlDatabase database_;
    QString connectionName_;

    void createTables();
};
