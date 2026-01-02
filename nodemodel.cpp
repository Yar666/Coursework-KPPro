#include "nodemodel.h"

NodeModel::NodeModel(QObject *parent)
    : QAbstractListModel{parent}
{}
int NodeModel::rowCount(const QModelIndex &parent) const {
    return nodesOrder.size();
}
QVariant NodeModel::data(const QModelIndex &index, int role) const {
    if(index.row() < 0 || index.row() > nodesOrder.size()-1){
        return QVariant{};
    }
    int nodeId {nodesOrder[index.row()]};
    const Node &node {nodes[nodeId]};
    switch(role){
    case NodeId: return node.id;
    case Position: return QVariant::fromValue(node.pos);
    case IsActive: return node.isActive;
    case Connections: {
        QVariantList list;
        for(int wireId: node.connectionIds) {
            list << wireId;
        }
        return list;
    }
    default: return QVariant();
    }
}
// enum Roles {
//     NodeId = Qt::UserRole+1,
//     Position,
//     IsActive,
//     Connections,
// };
QHash<int, QByteArray> NodeModel::roleNames() const {
    return {
        {NodeId, "nodeId"},
        {Position, "position"},
        {IsActive, "isActive"},
        {Connections, "connections"}
    };
}
void NodeModel::addNode(int nodeId, QPoint pos){
    beginInsertRows(QModelIndex(), nodesOrder.size(), nodesOrder.size());
    nodes.insert(nodeId, {nodeId, pos});
    nodesOrder.append(nodeId);
    nodesIndex.insert(nodeId, nodesOrder.size()-1);
    endInsertRows();
    return;
}
Q_INVOKABLE bool NodeModel::setNodeActiveStatus(int nodeId, bool isActive){
    if(!nodes.contains(nodeId)){
        qWarning() << "There is no node with this ID in the current graph" << Qt::endl;
        return false;
    }
    Node &node{nodes[nodeId]};
    if(node.isActive==isActive) return true;
    node.isActive = isActive;
    emit dataChanged(index(nodesIndex[nodeId]), index(nodesIndex[nodeId]), {IsActive});
    emit nodeStatusChanged(nodeId, isActive);
    return true;
}
Node* NodeModel::getNode(int nodeId){
    auto node {nodes.find(nodeId)};;
    if(node != nodes.end()){
        return &(*node);
    }
    return nullptr;
}
Q_INVOKABLE bool NodeModel::isNodeExist(int nodeId) const{
    return nodes.contains(nodeId);
}


