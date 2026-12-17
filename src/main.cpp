
#include <QApplication>
#include <QMessageBox>
#include <QSettings>

#include <memory>
#include <stdexcept>
#include <string>

#include "FileStorage.h"
#include "MainWindow.h"
#include "PhoneBook.h"
#include "PostgresStorage.h"

int main(int argc, char* argv[]) {
    // Отключаем системные диалоги macOS.
    // Используем стандартные диалоги Qt.
    QApplication::setAttribute(Qt::AA_DontUseNativeDialogs);

    QApplication app(argc, argv);

    try {
        QSettings settings("config.ini", QSettings::IniFormat);

        QString storageType =
            settings.value("storage/type", "file").toString();

        std::unique_ptr<IContactStorage> storage;

        if (storageType == "file") {
            QString filePath =
                settings.value("storage/file", "contacts.txt").toString();

            storage = std::make_unique<FileStorage>(
                filePath.toStdString()
            );
        }
        else if (storageType == "postgres") {
            QString username =
                settings.value("postgres/username").toString();

            if (username.isEmpty()) {
                username = qEnvironmentVariable("USER");
            }

            storage = std::make_unique<PostgresStorage>(
                settings.value("postgres/host", "localhost").toString(),
                settings.value("postgres/port", 5432).toInt(),
                settings.value("postgres/database", "phonebook").toString(),
                username,
                settings.value("postgres/password").toString()
            );
        }
        else {
            throw std::runtime_error(
                "Неизвестный тип хранилища в config.ini"
            );
        }

        PhoneBook phoneBook(std::move(storage));

        MainWindow window(phoneBook);
        window.show();

        return app.exec();

    } catch (const std::exception& e) {
        QMessageBox::critical(
            nullptr,
            "Ошибка запуска",
            QString::fromUtf8(e.what())
        );

        return 1;
    }
}
