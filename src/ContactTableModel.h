
#pragma once

#include <QAbstractTableModel>

#include <vector>

#include "PhoneBook.h"

class ContactTableModel : public QAbstractTableModel {
public:
    explicit ContactTableModel(
        PhoneBook& phoneBook,
        QObject* parent = nullptr
    );

    int rowCount(
        const QModelIndex& parent = QModelIndex()
    ) const override;

    int columnCount(
        const QModelIndex& parent = QModelIndex()
    ) const override;

    QVariant data(
        const QModelIndex& index,
        int role = Qt::DisplayRole
    ) const override;

    QVariant headerData(
        int section,
        Qt::Orientation orientation,
        int role = Qt::DisplayRole
    ) const override;

    void refresh();
    void setSearchCriteria(const SearchCriteria& criteria);

    size_t sourceIndex(int row) const;

private:
    PhoneBook& phoneBook_;
    SearchCriteria criteria_;
    std::vector<size_t> visibleRows_;
};
