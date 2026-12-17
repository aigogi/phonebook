
#include "PostgresStorage.h"

#include <QDate>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

#include <stdexcept>

namespace {

void checkQuery(const QSqlQuery& query, const QString& operation) {
    if (!query.lastError().isValid()) {
        return;
    }

    throw std::runtime_error(
        (operation + ": " + query.lastError().text()).toStdString()
    );
}

} // namespace

PostgresStorage::PostgresStorage(
    const QString& host,
    int port,
    const QString& database,
    const QString& username,
    const QString& password
) {
    connectionName_ = "phonebook_connection";

    if (QSqlDatabase::contains(connectionName_)) {
        QSqlDatabase::removeDatabase(connectionName_);
    }

    database_ = QSqlDatabase::addDatabase(
        "QPSQL",
        connectionName_
    );

    database_.setHostName(host);
    database_.setPort(port);
    database_.setDatabaseName(database);
    database_.setUserName(username);
    database_.setPassword(password);

    if (!database_.open()) {
        throw std::runtime_error(
            ("Не удалось подключиться к PostgreSQL: " +
             database_.lastError().text()).toStdString()
        );
    }

    createTables();
}

PostgresStorage::~PostgresStorage() {
    if (database_.isOpen()) {
        database_.close();
    }

    database_ = QSqlDatabase();

    if (QSqlDatabase::contains(connectionName_)) {
        QSqlDatabase::removeDatabase(connectionName_);
    }
}

void PostgresStorage::createTables() {
    QSqlQuery query(database_);

    query.exec(
        "CREATE TABLE IF NOT EXISTS contacts ("
        "id BIGSERIAL PRIMARY KEY,"
        "last_name TEXT NOT NULL,"
        "first_name TEXT NOT NULL,"
        "middle_name TEXT,"
        "address TEXT,"
        "birth_date DATE,"
        "email TEXT NOT NULL"
        ")"
    );

    checkQuery(query, "Создание таблицы contacts");

    query.exec(
        "CREATE TABLE IF NOT EXISTS phones ("
        "id BIGSERIAL PRIMARY KEY,"
        "contact_id BIGINT NOT NULL "
        "REFERENCES contacts(id) ON DELETE CASCADE,"
        "phone_type TEXT NOT NULL,"
        "phone_number TEXT NOT NULL"
        ")"
    );

    checkQuery(query, "Создание таблицы phones");
}

std::vector<Contact> PostgresStorage::load() {
    std::vector<Contact> contacts;

    QSqlQuery query(database_);

    if (!query.exec(
        "SELECT id, last_name, first_name, middle_name, "
        "address, birth_date, email "
        "FROM contacts ORDER BY id"
    )) {
        checkQuery(query, "Чтение контактов");
    }

    while (query.next()) {
        qint64 contactId = query.value("id").toLongLong();

        Contact contact;

        contact.setLastName(
            query.value("last_name").toString().toStdString()
        );

        contact.setFirstName(
            query.value("first_name").toString().toStdString()
        );

        contact.setMiddleName(
            query.value("middle_name").toString().toStdString()
        );

        contact.setAddress(
            query.value("address").toString().toStdString()
        );

        contact.setEmail(
            query.value("email").toString().toStdString()
        );

        if (!query.value("birth_date").isNull()) {
            QDate date = query.value("birth_date").toDate();

            contact.setBirthDate(
                date.toString("dd.MM.yyyy").toStdString()
            );
        }

        QSqlQuery phoneQuery(database_);

        phoneQuery.prepare(
            "SELECT phone_type, phone_number "
            "FROM phones WHERE contact_id = :contact_id "
            "ORDER BY id"
        );

        phoneQuery.bindValue(":contact_id", contactId);

        if (!phoneQuery.exec()) {
            checkQuery(phoneQuery, "Чтение телефонов");
        }

        while (phoneQuery.next()) {
            PhoneType type = phoneTypeFromString(
                phoneQuery.value("phone_type").toString().toStdString()
            );

            std::string number =
                phoneQuery.value("phone_number").toString().toStdString();

            contact.addPhone(type, number);
        }

        if (!contact.isComplete()) {
            throw std::runtime_error(
                "В PostgreSQL найден неполный контакт"
            );
        }

        contacts.push_back(contact);
    }

    return contacts;
}

void PostgresStorage::save(const std::vector<Contact>& contacts) {
    if (!database_.transaction()) {
        throw std::runtime_error(
            ("Не удалось начать транзакцию: " +
             database_.lastError().text()).toStdString()
        );
    }

    try {
        QSqlQuery deletePhones(database_);
        deletePhones.exec("DELETE FROM phones");
        checkQuery(deletePhones, "Очистка телефонов");

        QSqlQuery deleteContacts(database_);
        deleteContacts.exec("DELETE FROM contacts");
        checkQuery(deleteContacts, "Очистка контактов");

        for (const Contact& contact : contacts) {
            QSqlQuery insertContact(database_);

            insertContact.prepare(
                "INSERT INTO contacts "
                "(last_name, first_name, middle_name, address, "
                "birth_date, email) "
                "VALUES (:last_name, :first_name, :middle_name, "
                ":address, :birth_date, :email) "
                "RETURNING id"
            );

            insertContact.bindValue(
                ":last_name",
                QString::fromStdString(contact.lastName())
            );

            insertContact.bindValue(
                ":first_name",
                QString::fromStdString(contact.firstName())
            );

            insertContact.bindValue(
                ":middle_name",
                QString::fromStdString(contact.middleName())
            );

            insertContact.bindValue(
                ":address",
                QString::fromStdString(contact.address())
            );

            if (contact.birthDate().has_value()) {
                const Date& date = contact.birthDate().value();

                insertContact.bindValue(
                    ":birth_date",
                    QDate(date.year(), date.month(), date.day())
                );
            } else {
                insertContact.bindValue(":birth_date", QVariant());
            }

            insertContact.bindValue(
                ":email",
                QString::fromStdString(contact.email())
            );

            if (!insertContact.exec()) {
                checkQuery(insertContact, "Сохранение контакта");
            }

            if (!insertContact.next()) {
                throw std::runtime_error(
                    "PostgreSQL не вернул ID контакта"
                );
            }

            qint64 contactId =
                insertContact.value(0).toLongLong();

            for (const PhoneNumber& phone : contact.phones()) {
                QSqlQuery insertPhone(database_);

                insertPhone.prepare(
                    "INSERT INTO phones "
                    "(contact_id, phone_type, phone_number) "
                    "VALUES (:contact_id, :phone_type, :phone_number)"
                );

                insertPhone.bindValue(":contact_id", contactId);

                insertPhone.bindValue(
                    ":phone_type",
                    QString::fromStdString(
                        phoneTypeToString(phone.type)
                    )
                );

                insertPhone.bindValue(
                    ":phone_number",
                    QString::fromStdString(phone.number)
                );

                if (!insertPhone.exec()) {
                    checkQuery(insertPhone, "Сохранение телефона");
                }
            }
        }

        if (!database_.commit()) {
            throw std::runtime_error(
                ("Не удалось завершить транзакцию: " +
                 database_.lastError().text()).toStdString()
            );
        }

    } catch (...) {
        database_.rollback();
        throw;
    }
}
