
#include "ContactDialog.h"

#include <QComboBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

#include <stdexcept>

#include "Validator.h"

ContactDialog::ContactDialog(QWidget* parent)
    : QDialog(parent)
{
    setupUi();
}

ContactDialog::ContactDialog(const Contact& contact, QWidget* parent)
    : QDialog(parent)
{
    setupUi();
    loadContact(contact);
}

void ContactDialog::setupUi() {
    setWindowTitle("Контакт");
    resize(500, 550);

    lastNameEdit_ = new QLineEdit(this);
    firstNameEdit_ = new QLineEdit(this);
    middleNameEdit_ = new QLineEdit(this);
    addressEdit_ = new QLineEdit(this);
    birthDateEdit_ = new QLineEdit(this);
    emailEdit_ = new QLineEdit(this);

    birthDateEdit_->setPlaceholderText("ДД.ММ.ГГГГ");

    QFormLayout* form = new QFormLayout();

    form->addRow("Фамилия *:", lastNameEdit_);
    form->addRow("Имя *:", firstNameEdit_);
    form->addRow("Отчество:", middleNameEdit_);
    form->addRow("Адрес:", addressEdit_);
    form->addRow("Дата рождения:", birthDateEdit_);
    form->addRow("Email *:", emailEdit_);

    phoneTypeCombo_ = new QComboBox(this);
    phoneTypeCombo_->addItem("Рабочий", static_cast<int>(PhoneType::Work));
    phoneTypeCombo_->addItem("Домашний", static_cast<int>(PhoneType::Home));
    phoneTypeCombo_->addItem("Служебный", static_cast<int>(PhoneType::Service));

    phoneNumberEdit_ = new QLineEdit(this);
    phoneNumberEdit_->setPlaceholderText("+78121234567");

    QPushButton* addPhoneButton = new QPushButton("Добавить телефон", this);
    QPushButton* removePhoneButton = new QPushButton("Удалить выбранный", this);

    QHBoxLayout* phoneInputLayout = new QHBoxLayout();
    phoneInputLayout->addWidget(phoneTypeCombo_);
    phoneInputLayout->addWidget(phoneNumberEdit_);
    phoneInputLayout->addWidget(addPhoneButton);

    phoneList_ = new QListWidget(this);

    QVBoxLayout* phoneLayout = new QVBoxLayout();
    phoneLayout->addWidget(new QLabel("Телефоны *:", this));
    phoneLayout->addLayout(phoneInputLayout);
    phoneLayout->addWidget(phoneList_);
    phoneLayout->addWidget(removePhoneButton);

    QDialogButtonBox* buttons = new QDialogButtonBox(
        QDialogButtonBox::Save | QDialogButtonBox::Cancel,
        this
    );

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(form);
    mainLayout->addLayout(phoneLayout);
    mainLayout->addWidget(buttons);

    connect(addPhoneButton, &QPushButton::clicked,
            this, [this]() { addPhone(); });

    connect(removePhoneButton, &QPushButton::clicked,
            this, [this]() { removePhone(); });

    connect(buttons, &QDialogButtonBox::accepted, this, [this]() {
        try {
            getContact();
            QDialog::accept();
        } catch (const std::exception& e) {
            QMessageBox::warning(
                this,
                "Ошибка ввода",
                QString::fromUtf8(e.what())
            );
        }
    });

    connect(buttons, &QDialogButtonBox::rejected,
            this, &QDialog::reject);
}

void ContactDialog::loadContact(const Contact& contact) {
    lastNameEdit_->setText(
        QString::fromStdString(contact.lastName())
    );

    firstNameEdit_->setText(
        QString::fromStdString(contact.firstName())
    );

    middleNameEdit_->setText(
        QString::fromStdString(contact.middleName())
    );

    addressEdit_->setText(
        QString::fromStdString(contact.address())
    );

    emailEdit_->setText(
        QString::fromStdString(contact.email())
    );

    if (contact.birthDate().has_value()) {
        birthDateEdit_->setText(
            QString::fromStdString(contact.birthDate()->toString())
        );
    }

    for (const PhoneNumber& phone : contact.phones()) {
        QString typeName;

        switch (phone.type) {
            case PhoneType::Work:
                typeName = "Рабочий";
                break;
            case PhoneType::Home:
                typeName = "Домашний";
                break;
            case PhoneType::Service:
                typeName = "Служебный";
                break;
        }

        QListWidgetItem* item = new QListWidgetItem(
            typeName + ": " + QString::fromStdString(phone.number),
            phoneList_
        );

        item->setData(
            Qt::UserRole,
            static_cast<int>(phone.type)
        );

        item->setData(
            Qt::UserRole + 1,
            QString::fromStdString(phone.number)
        );
    }
}

void ContactDialog::addPhone() {
    QString number = phoneNumberEdit_->text().trimmed();

    if (!Validator::isValidPhone(number.toStdString())) {
        QMessageBox::warning(
            this,
            "Ошибка",
            "Введите корректный номер телефона."
        );
        return;
    }

    PhoneType type = static_cast<PhoneType>(
        phoneTypeCombo_->currentData().toInt()
    );

    QString typeName = phoneTypeCombo_->currentText();

    QListWidgetItem* item = new QListWidgetItem(
        typeName + ": " + number,
        phoneList_
    );

    item->setData(Qt::UserRole, static_cast<int>(type));
    item->setData(Qt::UserRole + 1, number);

    phoneNumberEdit_->clear();
}

void ContactDialog::removePhone() {
    int row = phoneList_->currentRow();

    if (row >= 0) {
        delete phoneList_->takeItem(row);
    }
}

Contact ContactDialog::getContact() const {
    Contact contact;

    contact.setLastName(lastNameEdit_->text().toStdString());
    contact.setFirstName(firstNameEdit_->text().toStdString());
    contact.setMiddleName(middleNameEdit_->text().toStdString());
    contact.setAddress(addressEdit_->text().toStdString());
    contact.setBirthDate(birthDateEdit_->text().toStdString());
    contact.setEmail(emailEdit_->text().toStdString());

    for (int i = 0; i < phoneList_->count(); ++i) {
        QListWidgetItem* item = phoneList_->item(i);

        PhoneType type = static_cast<PhoneType>(
            item->data(Qt::UserRole).toInt()
        );

        QString number = item->data(Qt::UserRole + 1).toString();

        contact.addPhone(type, number.toStdString());
    }

    if (!contact.isComplete()) {
        throw std::invalid_argument(
            "Заполните обязательные поля и добавьте хотя бы один телефон."
        );
    }

    return contact;
}
