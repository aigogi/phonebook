# Телефонный справочник

Курсовая работа по ООП на C++.

## Возможности

- Задача 1: консольное приложение с хранением контактов в файле.
- Задача 2: графический интерфейс на Qt.
- Хранение данных в текстовом файле или PostgreSQL.
- Добавление, редактирование и удаление контактов.
- Поиск и сортировка контактов.

## Требования

- C++17
- CMake
- Qt 6 (Widgets, Sql)
- PostgreSQL (для соответствующего режима)

## Сборка

Выполните из корневой папки проекта:

    cmake -S . -B build
    cmake --build build

## Настройка

Создайте локальный конфигурационный файл:

    cp config.example.ini config.ini

Откройте config.ini и настройте хранилище.

Для файлового хранения укажите:

    [storage]
    type=file
    file=contacts.txt

Для PostgreSQL укажите:

    [storage]
    type=postgres
    file=contacts.txt

    [postgres]
    host=localhost
    port=5432
    database=phonebook
    username=YOUR_USERNAME
    password=

Замените YOUR_USERNAME на имя своего пользователя PostgreSQL.

## Запуск

Запустите приложение из корневой папки проекта:

    ./build/phonebook

Локальный config.ini не добавляется в Git.
