
#include "MainWindow.h"

#include <QHeaderView>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QStatusBar>
#include <QTableView>
#include <QVBoxLayout>

#include <exception>

#include "ContactDialog.h"
#include "ContactTableModel.h"

MainWindow::MainWindow(PhoneBook& phoneBook, QWidget* parent)
    : QMainWindow(parent),
      phoneBook_(phoneBook)
{
    setWindowTitle("Телефонный справочник");
    resize(1200, 750);

    model_ = new ContactTableModel(phoneBook_, this);

    table_ = new QTableView(this);
    table_->setModel(model_);

    table_->setSelectionBehavior(QAbstractItemView::SelectRows);
    table_->setSelectionMode(QAbstractItemView::SingleSelection);
    table_->setEditTriggers(QAbstractItemView::NoEditTriggers);

    table_->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
    );

    table_->verticalHeader()->setSectionResizeMode(
        QHeaderView::ResizeToContents
    );

    // Поля поиска.
    lastNameSearch_ = new QLineEdit(this);
    firstNameSearch_ = new QLineEdit(this);
    middleNameSearch_ = new QLineEdit(this);
    addressSearch_ = new QLineEdit(this);
    emailSearch_ = new QLineEdit(this);
    phoneSearch_ = new QLineEdit(this);

    lastNameSearch_->setPlaceholderText("Фамилия");
    firstNameSearch_->setPlaceholderText("Имя");
    middleNameSearch_->setPlaceholderText("Отчество");
    addressSearch_->setPlaceholderText("Адрес");
    emailSearch_->setPlaceholderText("Email");
    phoneSearch_->setPlaceholderText("Телефон");

    QGroupBox* searchGroup = new QGroupBox(
        "Поиск (можно заполнить несколько полей)",
        this
    );

    QGridLayout* searchLayout = new QGridLayout(searchGroup);

    searchLayout->addWidget(new QLabel("Фамилия:", this), 0, 0);
    searchLayout->addWidget(lastNameSearch_, 0, 1);

    searchLayout->addWidget(new QLabel("Имя:", this), 0, 2);
    searchLayout->addWidget(firstNameSearch_, 0, 3);

    searchLayout->addWidget(new QLabel("Отчество:", this), 1, 0);
    searchLayout->addWidget(middleNameSearch_, 1, 1);

    searchLayout->addWidget(new QLabel("Адрес:", this), 1, 2);
    searchLayout->addWidget(addressSearch_, 1, 3);

    searchLayout->addWidget(new QLabel("Email:", this), 2, 0);
    searchLayout->addWidget(emailSearch_, 2, 1);

    searchLayout->addWidget(new QLabel("Телефон:", this), 2, 2);
    searchLayout->addWidget(phoneSearch_, 2, 3);

    QPushButton* searchButton = new QPushButton("Найти", this);
    QPushButton* clearSearchButton = new QPushButton(
        "Сбросить поиск",
        this
    );

    searchLayout->addWidget(searchButton, 3, 2);
    searchLayout->addWidget(clearSearchButton, 3, 3);

    // Кнопки управления контактами.
    QPushButton* addButton = new QPushButton("Добавить", this);
    QPushButton* editButton = new QPushButton("Редактировать", this);
    QPushButton* deleteButton = new QPushButton("Удалить", this);

    QHBoxLayout* buttonLayout = new QHBoxLayout();

    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(editButton);
    buttonLayout->addWidget(deleteButton);
    buttonLayout->addStretch();

    QVBoxLayout* mainLayout = new QVBoxLayout();

    mainLayout->addLayout(buttonLayout);
    mainLayout->addWidget(searchGroup);
    mainLayout->addWidget(table_);

    QWidget* centralWidget = new QWidget(this);
    centralWidget->setLayout(mainLayout);

    setCentralWidget(centralWidget);

    // Подключение кнопок контактов.
    connect(addButton, &QPushButton::clicked,
            this, [this]() { addContact(); });

    connect(editButton, &QPushButton::clicked,
            this, [this]() { editContact(); });

    connect(deleteButton, &QPushButton::clicked,
            this, [this]() { deleteContact(); });

    // Подключение поиска.
    connect(searchButton, &QPushButton::clicked,
            this, [this]() { applySearch(); });

    connect(clearSearchButton, &QPushButton::clicked,
            this, [this]() { clearSearch(); });

    // Сортировка нажатием на заголовок столбца.
    connect(
        table_->horizontalHeader(),
        &QHeaderView::sectionClicked,
        this,
        [this](int column) {
            sortByColumn(column);
        }
    );

    updateStatus();
}

void MainWindow::addContact() {
    ContactDialog dialog(this);

    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    try {
        Contact contact = dialog.getContact();

        phoneBook_.add(contact);
        model_->refresh();
        updateStatus();

    } catch (const std::exception& e) {
        QMessageBox::critical(
            this,
            "Ошибка",
            QString::fromUtf8(e.what())
        );
    }
}

void MainWindow::editContact() {
    QModelIndex index = table_->currentIndex();

    if (!index.isValid()) {
        QMessageBox::information(
            this,
            "Редактирование",
            "Сначала выберите контакт в таблице."
        );
        return;
    }

    size_t originalIndex = model_->sourceIndex(index.row());

    ContactDialog dialog(
        phoneBook_.contacts()[originalIndex],
        this
    );

    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    try {
        Contact contact = dialog.getContact();

        phoneBook_.update(originalIndex, contact);
        model_->refresh();
        updateStatus();

    } catch (const std::exception& e) {
        QMessageBox::critical(
            this,
            "Ошибка",
            QString::fromUtf8(e.what())
        );
    }
}

void MainWindow::deleteContact() {
    QModelIndex index = table_->currentIndex();

    if (!index.isValid()) {
        QMessageBox::information(
            this,
            "Удаление",
            "Сначала выберите контакт в таблице."
        );
        return;
    }

    QMessageBox::StandardButton answer = QMessageBox::question(
        this,
        "Удаление контакта",
        "Вы действительно хотите удалить выбранный контакт?",
        QMessageBox::Yes | QMessageBox::No
    );

    if (answer != QMessageBox::Yes) {
        return;
    }

    try {
        size_t originalIndex = model_->sourceIndex(index.row());

        phoneBook_.remove(originalIndex);

        model_->refresh();
        updateStatus();

    } catch (const std::exception& e) {
        QMessageBox::critical(
            this,
            "Ошибка",
            QString::fromUtf8(e.what())
        );
    }
}

void MainWindow::applySearch() {
    SearchCriteria criteria;

    criteria.lastName = lastNameSearch_->text().toStdString();
    criteria.firstName = firstNameSearch_->text().toStdString();
    criteria.middleName = middleNameSearch_->text().toStdString();
    criteria.address = addressSearch_->text().toStdString();
    criteria.email = emailSearch_->text().toStdString();
    criteria.phone = phoneSearch_->text().toStdString();

    model_->setSearchCriteria(criteria);
    updateStatus();
}

void MainWindow::clearSearch() {
    lastNameSearch_->clear();
    firstNameSearch_->clear();
    middleNameSearch_->clear();
    addressSearch_->clear();
    emailSearch_->clear();
    phoneSearch_->clear();

    model_->setSearchCriteria(SearchCriteria{});
    updateStatus();
}

void MainWindow::sortByColumn(int column) {
    // Последний столбец содержит телефоны.
    // Сортировка по нему не предусмотрена.
    if (column < 0 || column > 5) {
        return;
    }

    if (sortedColumn_ == column) {
        sortAscending_ = !sortAscending_;
    } else {
        sortedColumn_ = column;
        sortAscending_ = true;
    }

    SortField field;

    switch (column) {
        case 0:
            field = SortField::LastName;
            break;

        case 1:
            field = SortField::FirstName;
            break;

        case 2:
            field = SortField::MiddleName;
            break;

        case 3:
            field = SortField::Address;
            break;

        case 4:
            field = SortField::BirthDate;
            break;

        case 5:
            field = SortField::Email;
            break;

        default:
            return;
    }

    try {
        phoneBook_.sortBy(field, sortAscending_);

        model_->refresh();
        updateStatus();

    } catch (const std::exception& e) {
        QMessageBox::critical(
            this,
            "Ошибка сортировки",
            QString::fromUtf8(e.what())
        );
    }
}

void MainWindow::updateStatus() {
    statusBar()->showMessage(
        "Показано контактов: " +
        QString::number(model_->rowCount()) +
        " из " +
        QString::number(phoneBook_.size())
    );
}
