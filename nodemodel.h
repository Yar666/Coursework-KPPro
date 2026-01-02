#ifndef NODEMODEL_H
#define NODEMODEL_H

#include <QAbstractListModel>
#include <QObject>
#include "node.h"

class NodeModel : public QAbstractListModel
{
    Q_OBJECT
public:
    enum Roles {
        NodeId = Qt::UserRole+1,
        Position,
        IsActive,
        Connections,
    };
    explicit NodeModel(QObject *parent = nullptr);
    int rowCount(const QModelIndex &parent = QModelIndex()) const;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;

    void addNode(int nodeId, QPoint pos);
    bool setNodeActiveStatus(int nodeId, bool isActive);
    Node* getNode(int nodeId);
    Q_INVOKABLE bool isNodeExist(int nodeId) const;
signals:
    void nodeStatusChanged(int nodeId, bool status);
protected:
    QHash<int, QByteArray> roleNames() const;
private:
    QHash<int, Node> nodes; // key = node
    QVector<int> nodesOrder; // row -> nodeId
    QHash<int, int> nodesIndex; // nodeId(QMap) -> row(nodeOrder)

};

#endif // NODEMODEL_H
