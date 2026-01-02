#ifndef WIREMODEL_H
#define WIREMODEL_H

#include <QAbstractListModel>
#include <QObject>
#include <QMap>
#include <QSet>
#include "wire.h"
using namespace std;
class WireModel : public QAbstractListModel
{
    Q_OBJECT
public:
    enum Roles {
        WireId = Qt::UserRole+1,
        StartPos,
        EndPos,
        StartNodeId,
        EndNodeId,
        IsVisible,
        IsWireActive,
        ForwardDirection,
    };
    explicit WireModel(QObject *parent = nullptr);
    int rowCount(const QModelIndex &parent = QModelIndex()) const;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;

    void addWire(int wireId, Wire wire);
    void setWireActiveStatus(int wireId, bool isActive, bool forward);
    void setVisible(int wireId, bool visible);
    const Wire* getWireInfo(int wireId) const;
signals:
    void wireFullyAnimated(int wireId);
protected:
    QHash<int, QByteArray> roleNames() const;
private:
    QHash<int, Wire> wires;
    QVector<int> wiresOrder;
    QHash<int,int> wiresIndex;
};











// class WireModel : public QAbstractListModel
// {
//     Q_OBJECT
// public:
//     enum Roles {
//         NodeId = Qt::UserRole+1,
//         WireId,
//         StartWirePos,
//         EndWirePos,
//         // Thickness,
//         IsNodeActive,
//         IsWireActive,
//         // AnimationIsFinished,
//         PropagationDirectionInWire,
//     };
//     // enum Roles {
//     //     WireId = Qt::UserRole+1,
//     //     StartPos,
//     //     EndPos,
//     //     Thickness,
//     //     IsActive,
//     //     AnimationIsFinished,
//     //     Direction,
//     // };
//     explicit WireModel(QObject *parent = nullptr);
//     int rowCount(const QModelIndex &parent = QModelIndex()) const;
//     QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;

//     // void addWire(int id, QPoint startPos, QPoint endPos, int thickness = 5, bool isActive = false);
//     // Q_INVOKABLE void toggleWireActive(int id, bool isActive);
//     // void connectWires(int parentId, int childId);
//     // Q_INVOKABLE void activateAdjacentWires(int parent);
//     // Q_INVOKABLE void disactivateAdjacentWires(int parent);
//     // Q_INVOKABLE bool isActiveWire(int wire){
//     //     return wires[wire].isActive;
//     // }

//     int addNode(QPoint position);
//     int connectNodes(int nodeId1, int nodeId2);
//     Q_INVOKABLE void activateNode(int nodeId);
//     Q_INVOKABLE void deactivateNode(int nodeId);


// protected:
//     QHash<int, QByteArray> roleNames() const;
// private:
//     bool checkIndexBound(int value) const;
//     // int findWireIndexById(int id) const;
//     // QVector<SingleWire> wires;
//     QMap<int, Node> nodes;
//     QMap<int, Wire> wires;
//     QVector<int> nodeOrder;
//     QSet<int> _visited{};
// };

#endif // WIREMODEL_H
