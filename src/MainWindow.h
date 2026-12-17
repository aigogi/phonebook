
#pragma once

#include <QMainWindow>

#include "PhoneBook.h"

class QTableView;
class ContactTableModel;
class QLineEdit;

class MainWindow : public QMainWindow {
public:
    explicit MainWindow(
        PhoneBook& phoneBook,
        QWidget* parent = nullptr
    );

private:
    void addContact();
    void editContact();
    void deleteContact();
    void updateStatus();

    void applySearch();
    void clearSearch();
    void sortByColumn(int column);

    PhoneBook& phoneBook_;

    ContactTableModel* model_;
    QTableView* table_;

    QLineEdit* lastNameSearch_;
    QLineEdit* firstNameSearch_;
    QLineEdit* middleNameSearch_;
    QLineEdit* addressSearch_;
    QLineEdit* emailSearch_;
    QLineEdit* phoneSearch_;

    int sortedColumn_ = -1;
    bool sortAscending_ = true;
};
