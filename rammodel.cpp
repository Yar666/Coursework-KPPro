#include "rammodel.h"

RamModel::RamModel(QObject *parent)
    : QAbstractListModel{parent}
{
    RAMData.resize(0xff+1);
    clear();
    for(int i{}; i < RAMData.size(); i++){
        elementModeDisplay[i] = DisplayDataModes::BIN;
    }
}
int RamModel::rowCount(const QModelIndex &parent) const {
    return RAMData.size();
}
QVariant RamModel::data(const QModelIndex &index, int role) const {
    if(index.row() < 0 || index.row() > RAMData.size()-1){
        qWarning() << "The address is outside the valid range" << Qt::endl;
        return QVariant();
    }
    switch(role){
    case Address: return index.row();
    case Data: return RAMData[index.row()];
    case DisplayMode: return elementModeDisplay[index.row()];
    }
    return QVariant();
}
QHash<int, QByteArray> RamModel::roleNames() const {
    return {
        {Address, "address"},
        {Data, "data"},
        {DisplayMode, "displayMode"}
        };
}

Q_INVOKABLE void RamModel::setDataInCell(int address, int data, DisplayDataModes mode){
    if(address < 0 || address > RAMData.size()-1){
        qWarning() << "The address is outside the valid range" << Qt::endl;
        return;
    }
    RAMData[address] = data;
    if(mode != DisplayDataModes::NoChange){
        setModeDisplay(address, mode);
    }

    emit dataChanged(index(address), index(address), {Data});
}
Q_INVOKABLE int RamModel::getAmountOfCell(){
    return RAMData.size();
}
int RamModel::getData(int address){
    if(address < 0 || address > RAMData.size()-1){
        qWarning() << "The address is outside the valid range" << Qt::endl;
        return -1;
    }
    return RAMData[address];
}
Q_INVOKABLE void RamModel::setModeDisplay(int address, DisplayDataModes mode){
    if(address < 0 || address > RAMData.size()-1){
        qWarning() << "The address is outside the valid range";
        return;
    }
    if(elementModeDisplay[address] == mode){
        return;
    }
    qDebug() << "Display mode changed to address [" << address <<"]";
    elementModeDisplay[address] = mode;
    emit dataChanged(index(address), index(address), {DisplayMode});
}
void RamModel::clear(){
    RAMData.fill(0);
    elementModeDisplay.clear();
    emit dataChanged(index(0), index(RAMData.size()-1), {DisplayMode});
}
