
#pragma once

#include <QDialog>

#include "Contact.h"

class QLineEdit;
class QComboBox;
class QListWidget;

class ContactDialog : public QDialog {
public:
    explicit ContactDialog(QWidget* parent = nullptr);
    ContactDialog(const Contact& contact, QWidget* parent = nullptr);

    Contact getContact() const;

private:
    void setupUi();
    void loadContact(const Contact& contact);
    void addPhone();
    void removePhone();

    QLineEdit* lastNameEdit_;
    QLineEdit* firstNameEdit_;
    QLineEdit* middleNameEdit_;
    QLineEdit* addressEdit_;
    QLineEdit* birthDateEdit_;
    QLineEdit* emailEdit_;

    QComboBox* phoneTypeCombo_;
    QLineEdit* phoneNumberEdit_;
    QListWidget* phoneList_;
};
