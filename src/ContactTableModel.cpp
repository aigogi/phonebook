
#include <stdexcept>

#include "ContactTableModel.h"

#include <QString>
#include <QStringList>

#include "PhoneNumber.h"

ContactTableModel::ContactTableModel(
    PhoneBook& phoneBook,
    QObject* parent
)
    : QAbstractTableModel(parent),
      phoneBook_(phoneBook)
{
    refresh();
}

int ContactTableModel::rowCount(const QModelIndex& parent) const {
    if (parent.isValid()) {
        return 0;
    }

    return static_cast<int>(visibleRows_.size());
}

int ContactTableModel::columnCount(const QModelIndex& parent) const {
    if (parent.isValid()) {
        return 0;
    }

    return 7;
}

QVariant ContactTableModel::data(
    const QModelIndex& index,
    int role
) const {
    if (!index.isValid() || role != Qt::DisplayRole) {
        return QVariant();
    }

    if (index.row() < 0 ||
        index.row() >= static_cast<int>(visibleRows_.size())) {
        return QVariant();
    }

    size_t originalIndex = visibleRows_[index.row()];

    const auto& contacts = phoneBook_.contacts();

    if (originalIndex >= contacts.size()) {
        return QVariant();
    }

    const Contact& contact = contacts[originalIndex];

    switch (index.column()) {
        case 0:
            return QString::fromStdString(contact.lastName());

        case 1:
            return QString::fromStdString(contact.firstName());

        case 2:
            return QString::fromStdString(contact.middleName());

        case 3:
            return QString::fromStdString(contact.address());

        case 4:
            if (contact.birthDate().has_value()) {
                return QString::fromStdString(
                    contact.birthDate()->toString()
                );
            }
            return QString();

        case 5:
            return QString::fromStdString(contact.email());

        case 6: {
            QStringList phoneList;

            for (const PhoneNumber& phone : contact.phones()) {
                phoneList.append(
                    QString::fromStdString(
                        phoneTypeToString(phone.type)
                    )
                    + ": "
                    + QString::fromStdString(phone.number)
                );
            }

            return phoneList.join("\n");
        }

        default:
            return QVariant();
    }
}

QVariant ContactTableModel::headerData(
    int section,
    Qt::Orientation orientation,
    int role
) const {
    if (role != Qt::DisplayRole) {
        return QVariant();
    }

    if (orientation == Qt::Vertical) {
        return section + 1;
    }

    switch (section) {
        case 0: return "Фамилия";
        case 1: return "Имя";
        case 2: return "Отчество";
        case 3: return "Адрес";
        case 4: return "Дата рождения";
        case 5: return "Email";
        case 6: return "Телефоны";
        default: return QVariant();
    }
}

void ContactTableModel::refresh() {
    beginResetModel();

    visibleRows_.clear();

    if (criteria_.empty()) {
        for (size_t i = 0; i < phoneBook_.size(); ++i) {
            visibleRows_.push_back(i);
        }
    } else {
        visibleRows_ = phoneBook_.search(criteria_);
    }

    endResetModel();
}

void ContactTableModel::setSearchCriteria(
    const SearchCriteria& criteria
) {
    criteria_ = criteria;
    refresh();
}

size_t ContactTableModel::sourceIndex(int row) const {
    if (row < 0 ||
        row >= static_cast<int>(visibleRows_.size())) {
        throw std::out_of_range("Неверный номер строки");
    }

    return visibleRows_[row];
}
