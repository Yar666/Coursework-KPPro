#include "wiremodel.h"
WireModel::WireModel(QObject *parent):QAbstractListModel{parent}{}
void WireModel::addWire(int wireId, Wire wire){
    beginInsertRows(QModelIndex(), wiresOrder.size(), wiresOrder.size());
    wires.insert(wireId, wire);
    wiresOrder.append(wireId);
    wiresIndex.insert(wireId, wiresOrder.size()-1);
    endInsertRows();
}
void WireModel::setWireActiveStatus(int wireId, bool isActive, bool forward){
    Wire& wire {wires[wireId]};
    if(wire.isActive == isActive) return;
    wire.isActive = isActive;
    wire.forwardDirection = forward;
    emit dataChanged(index(wiresIndex[wireId]), index(wiresIndex[wireId]), {ForwardDirection, IsWireActive});
}
const Wire* WireModel::getWireInfo(int wireId) const {
    auto wire {wires.find(wireId)};
    if(wire != wires.end()){
        return &(*wire);
    }
    return nullptr;
}
void WireModel::setVisible(int wireId, bool visible){
    wires[wireId].isVisible = visible;
    emit dataChanged(index(wiresIndex[wireId]),index(wiresIndex[wireId]), {IsVisible});
}
int WireModel::rowCount(const QModelIndex &parent) const{
    return wiresOrder.size();
}
QVariant WireModel::data(const QModelIndex &index, int role) const{
    if(index.row() < 0 || index.row() > wiresOrder.size()){
        qWarning() << "Index outside the array" << Qt::endl;
        return QVariant{};
    }
    int wireId {wiresOrder[index.row()]};
    const Wire& wire{wires[wireId]};
    switch(role){
    case WireId: return wire.id;
    case StartPos: return QVariant::fromValue(wire.startPos);
    case EndPos: return QVariant::fromValue(wire.endPos);
    case StartNodeId: return wire.startNodeId;
    case EndNodeId: return wire.endNodeId;
    case IsVisible: return wire.isVisible;
    case IsWireActive: return wire.isActive;
    case ForwardDirection: return wire.forwardDirection;
    default: return QVariant{};
    }
}
// enum Roles {
//     WireId = Qt::UserRole+1,
//     StartPos,
//     EndPos,
//     StartNodeId,
//     EndNodeId,
//     IsWireActive,
//     ForwardDirection,
// };
QHash<int, QByteArray> WireModel::roleNames() const{
    return {
        {WireId, "wireId"},
        {StartPos, "startPos"},
        {EndPos, "endPos"},
        {StartNodeId, "startNodeId"},
        {EndNodeId, "endNodeId"},
        {IsWireActive, "isWireActive"},
        {ForwardDirection, "forwardDirection"},
        {IsVisible,"isVisible"}
    };
}











// int WireModel::addNode(QPoint position){
//     static int nextId {};
//     int id {nextId++};
//     nodes.insert(id, {id, position, false});
//     return id;
// }
// int WireModel::connectNodes(int nodeId1, int nodeId2){
//     if(!nodes.contains(nodeId1) || !nodes.contains(nodeId2)){
//         qWarning() << "A node with this ID does not exist" << Qt::endl;
//         return -1;
//     }
//     static int nextWireId {};
//     int wireId{nextWireId++};

//     Node* node1 {&nodes[nodeId1]};
//     Node* node2 {&nodes[nodeId2]};

//     Wire* _wire = new Wire{wireId, node1, node2};
//     qInfo()<<"Wire"<<wireId<<"is connected to node "<<node1->id<<" and node"<<node2->id<< Qt::endl;

//     node1->connections.append(_wire);
//     node2->connections.append(_wire);
//     beginInsertRows(QModelIndex(), wires.size()-1, wires.size()-1);
//     wires.insert((int)wires.size(), *_wire);
//     endInsertRows();
//     return wireId;
// }
// Q_INVOKABLE void WireModel::activateNode(int nodeId){
//     const Node* _node {&nodes[nodeId]};
//     for(const auto& el: _node->connections){
//         if(el->isActive) continue;
//         if(el->startNode == _node){
//             el->endNode->isActive = true;
//             el->forwardDirection = true;
//             el->isActive = true;
//         } else if (el->endNode == _node){
//             el->forwardDirection = false;
//             el->startNode->isActive = true;
//             el->isActive = true;
//         }
//         emit dataChanged(index(el->id), index(el->id), {???});
//     }
// }
// Q_INVOKABLE void WireModel::deactivateNode(int nodeId){

// }






















// int WireModel::findWireIndexById(int id) const {
//     for (int i = 0; i < wires.size(); ++i)
//         if (wires[i].id == id) return i;
//     return -1;
// }

// void WireModel::addWire(int id, QPoint startPos, QPoint endPos, int thickness, bool isActive){
//     beginInsertRows(QModelIndex(), wires.count(), wires.count());
//     wires.append({id, startPos, endPos, thickness, isActive});
//     endInsertRows();
// }

// Q_INVOKABLE void WireModel::toggleWireActive(int wireId, bool isActive){
//     int idx = findWireIndexById(wireId);
//     if (idx == -1) {
//         qWarning() << "toggleWireActive: id not found" << wireId;
//         return;
//     }

//     wires[idx].isActive = isActive;
//     emit dataChanged(index(idx), index(idx), {IsActive});
//     return;
// }

// void WireModel::connectWires(int parentId, int childId){
//     int pIndex = findWireIndexById(parentId);
//     int cIndex = findWireIndexById(childId);
//     if (pIndex == -1 || cIndex == -1){
//         qWarning() << "connectWires: parentId or childId not found" << parentId << childId;
//         return;
//     }
//     if (!wires[pIndex].children.contains(childId)) wires[pIndex].children.append(childId);
//     if (!wires[cIndex].parents.contains(parentId))  wires[cIndex].parents.append(parentId);
// }
// Q_INVOKABLE void WireModel::activateAdjacentWires(int wireId){
//     if(checkIndexBound(wireId)){
//         qWarning() << "Array out of bounds error" << Qt::endl;
//         return;
//     }
//     if(!wires[wireId].isActive){ toggleWireActive(wireId, true); return;}
//     for(int& parentId: wires[wireId].parents){
//         if(_visited.contains(parentId)) continue;
//         qDebug() << "Enabling parent [" <<parentId<< "] id" << Qt::endl;

//         wires[findWireIndexById(parentId)].direction = PropagationDirection::backward;
//         emit dataChanged(index(findWireIndexById(parentId)), index(findWireIndexById(parentId)), {Direction});
//         toggleWireActive(parentId, true);
//         _visited.insert(parentId);
//     }
//     for(int& childId: wires[wireId].children){
//         if(_visited.contains(childId)) continue;
//         qDebug() << "Enabling childer [" <<childId<< "] id" << Qt::endl;
//         toggleWireActive(childId, true);
//         _visited.insert(childId);
//     }
// }
// Q_INVOKABLE void WireModel::disactivateAdjacentWires(int wireId){
//     if(checkIndexBound(wireId)){
//         qWarning() << "Array out of bounds error" << Qt::endl;
//         return;
//     }
//     for(int& parentId: wires[wireId].parents){
//         if(_visited.contains(parentId)) _visited.remove(parentId);
//         qDebug() << "Disabling parent [" <<parentId<< "] id" << Qt::endl;

//         toggleWireActive(parentId, false);
//         wires[findWireIndexById(parentId)].direction = PropagationDirection::forward;
//         emit dataChanged(index(findWireIndexById(parentId)), index(findWireIndexById(parentId)), {Direction});

//     }
//     for(int& childId: wires[wireId].children){
//         if(_visited.contains(childId)) _visited.remove(childId);
//         qDebug() << "Disabling childer [" <<childId<< "] id" << Qt::endl;
//         toggleWireActive(childId, false);
//     }
// }


























// WireModel::WireModel(QObject *parent)
//     : QAbstractListModel{parent}
// {}
// bool WireModel::checkIndexBound(int value) const {
//     if(value < 0 || value >= nodes.size()){
//         return true;
//     }
//     return false;
// }
// int WireModel::rowCount(const QModelIndex &parent) const{
//     Q_UNUSED(parent);
//     return nodeOrder.count();
// }
// enum Roles {
//     NodeId = Qt::UserRole+1,
//     WireId,
//     StartWirePos,
//     EndWirePos,
//     // Thickness,
//     IsNodeActive,
//     IsWireActive,
//     // AnimationIsFinished,
//     PropagationDirectionInWire,
// };
// QVariant WireModel::data(const QModelIndex &index, int role) const{
//     if(checkIndexBound(index.row())) {
//         qWarning() << "Array out of bounds error" << Qt::endl;
//         return QVariant();
//     }
//     const Wire wire = wires[index.row()];
//     const Node node = nodes[index.row()];
//     switch (role) {
//     case NodeId:
//         return QVariant::fromValue(node.id);
//     case WireId:
//         return QVariant::fromValue(wire.id);
//     case StartWirePos:
//         return QVariant::fromValue(wire.startNode->Pos);
//     case EndWirePos:
//         return QVariant::fromValue(wire.endNode->Pos);
//     case IsNodeActive:
//         return QVariant::fromValue(node.isActive);
//     case PropagationDirectionInWire:
//         return QVariant::fromValue(wire.forwardDirection);
//     }
//     return QVariant();
// }

// QHash<int, QByteArray> WireModel::roleNames() const {
//     QHash<int, QByteArray> roles;
//     roles[NodeId] = "nodeId";
//     roles[WireId] = "wireId";
//     roles[StartWirePos] = "startWirePos";
//     roles[EndWirePos] = "endWirePos";
//     roles[IsNodeActive] = "isNodeActive";
//     roles[PropagationDirectionInWire] = "propagationDirectionInWire";
//     roles[IsWireActive] = "isWireActive";
//     // roles[AnimationIsFinished] = "animationIsFinished";
//     // roles[Direction] = "direction";
//     return roles;
// }
// bool WireModel::checkIndexBound(int value) const {
//     if(value < 0 || value >= wires.size()){
//         return true;
//     }
//     return false;
// }
// int WireModel::rowCount(const QModelIndex &parent) const{
//     Q_UNUSED(parent);
//     return wires.count();
// }
// QVariant WireModel::data(const QModelIndex &index, int role) const{
//     if(checkIndexBound(index.row())) {
//         qWarning() << "Array out of bounds error" << Qt::endl;
//         return QVariant();
//     }
//     const SingleWire &wire {wires[index.row()]};
//     if(role == WireId){
//         return QVariant::fromValue(wire.id);
//     } else if (role == StartPos){
//         return QVariant::fromValue(wire.startPos);
//     } else if (role == EndPos){
//         return QVariant::fromValue(wire.endPos);
//     }else if (role == Thickness){
//         return QVariant::fromValue(wire.thickness);
//     }else if (role == IsActive){
//         return QVariant::fromValue(wire.isActive);
//     } else if(role == AnimationIsFinished){
//         return QVariant::fromValue(wire.animationIsFinished);
//     }else if(role == Direction){
//         if(wire.direction == PropagationDirection::forward){
//             return QString::fromStdString("Forward");
//         }
//         return QString::fromStdString("Backward");
//     }
//     return QVariant();
// }

// QHash<int, QByteArray> WireModel::roleNames() const {
//     QHash<int, QByteArray> roles;
//     roles[WireId] = "wireId";
//     roles[StartPos] = "startPos";
//     roles[EndPos] = "endPos";
//     roles[Thickness] = "thickness";
//     roles[IsActive] = "isActive";
//     roles[AnimationIsFinished] = "animationIsFinished";
//     roles[Direction] = "direction";
//     return roles;
// }
