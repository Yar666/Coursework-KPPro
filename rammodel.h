#ifndef RAMMODEL_H
#define RAMMODEL_H

#include <QAbstractListModel>
#include <QObject>
#include "AppTypes.h"
using namespace AppTypes;
class RamModel : public QAbstractListModel
{

    Q_OBJECT
public:
    enum Roles {
        Address = Qt::UserRole+1,
        Data,
        DisplayMode,
    };
    explicit RamModel(QObject *parent = nullptr);
    int rowCount(const QModelIndex &parent = QModelIndex()) const;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;

    int getData(int address);
    Q_INVOKABLE void setDataInCell(int address, int data, DisplayDataModes mode = DisplayDataModes::NoChange);
    Q_INVOKABLE int getAmountOfCell();
    Q_INVOKABLE void setModeDisplay(int address, DisplayDataModes mode);
    void clear();
protected:
    QHash<int, QByteArray> roleNames() const;
private:
    QVector<int> RAMData;
    QHash<int, DisplayDataModes> elementModeDisplay;
};

#endif // RAMMODEL_H
