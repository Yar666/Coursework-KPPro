#include "graphmodel.h"

GraphModel::GraphModel(QObject *parent)
    : QObject{parent}
{
    _wireModel = new WireModel{this};
    _nodeModel = new NodeModel{this};
    QObject::connect(_wireModel, &WireModel::wireFullyAnimated, this, &GraphModel::onWireFullyAnimated);
    QObject::connect(_nodeModel, &NodeModel::nodeStatusChanged, this, &GraphModel::onNodeStatusChanged);
}
void GraphModel::onNodeStatusChanged(int nodeId, bool status){
    const Node* nodeInfo {_nodeModel->getNode(nodeId)};
    if(nodeInfo == nullptr){
        qWarning() << "Undefined node id";
        return;
    }
    const Wire* wireInfo;
    for(const int& i: nodeInfo->connectionIds){
        wireInfo = _wireModel->getWireInfo(i);
        if(wireInfo->isActive == status) continue;
        if(suspendedConnections.contains({wireInfo->startNodeId, wireInfo->endNodeId}) || suspendedConnections.contains({wireInfo->endNodeId, wireInfo->startNodeId})) {
            qDebug() << "The connection between nodes ["<<wireInfo->startNodeId<<"] and ["<<wireInfo->endNodeId<<"] are suspended";
            continue;
        }
        qDebug() << "Changing active status of wire [" << i << "] id";
        if(wireInfo->startNodeId == nodeInfo->id){
            _wireModel->setWireActiveStatus(i, status, true);
        } else {
            _wireModel->setWireActiveStatus(i, status, false);
        }
    }
    if(nodesConnectedToOtherGraphs.contains(nodeId)){
        const auto& connections = nodesConnectedToOtherGraphs.value(nodeId);
        for(auto& i: connections){
            if(!i.otherGraph->_nodeModel->getNode(i.nodeId)->isActive){
                i.otherGraph->activateNode(i.nodeId);
            }
        }
    }
}
Q_INVOKABLE void GraphModel::addNode(int nodeId, QPoint position){
    if(nodeId == -1){
        qWarning() << "The node ID cannot be -1";
        return;
    }
    _nodeModel->addNode(nodeId, position);
}

void GraphModel::onWireFullyAnimated(int wireId){
    qDebug() << "Wire ["<<wireId<<"] fully animated. Changing status of next node";
    const Wire* wireInfo {_wireModel->getWireInfo(wireId)};
    if(wireInfo == nullptr){
        qWarning() << "Undefined wire id";
        return;
    }
    if(wireInfo->forwardDirection){
        qDebug() << "Forward propagation. Next node will be changed [" << wireInfo->endNodeId << "]";
        wireInfo->isActive ? activateNode(wireInfo->endNodeId) : deactivateNode(wireInfo->endNodeId);
    } else {
        qDebug() << "Backward propagation. Next node will be changed [" << wireInfo->endNodeId << "]";
        wireInfo->isActive ? activateNode(wireInfo->startNodeId) : deactivateNode(wireInfo->startNodeId);
    }

}
Q_INVOKABLE void GraphModel::connectNodes(int nodeId1, int nodeId2){
    Node* node1Info {_nodeModel->getNode(nodeId1)};
    Node* node2Info {_nodeModel->getNode(nodeId2)};
    if(node1Info == nullptr || node2Info == nullptr){
        qWarning() << "Undefined node id ["<<nodeId1<<"] or ["<<nodeId2<<"]";
        return;
    }
    static int nextWireId{};
    int wireId{nextWireId++};
    Wire newWire{wireId, node1Info->pos, node2Info->pos, nodeId1, nodeId2};
    _wireModel->addWire(wireId, newWire);
    node1Info->connectionIds.append(wireId);
    node2Info->connectionIds.append(wireId);
    qDebug() << "Nodes ["<<nodeId1<<"] and ["<<nodeId2<<"] connected";
}
Q_INVOKABLE void GraphModel::resumeNodesConnection(int nodeId1, int nodeId2){
    if(!suspendedConnections.contains({nodeId1, nodeId2})){
        qWarning() << "The connection between nodes ["<<nodeId1<<"] and ["<<nodeId2<<"] is not frozen";
        return;
    }
    suspendedConnections.remove({nodeId1, nodeId2});
}
Q_INVOKABLE void GraphModel::resumeAllConnection(){
    suspendedConnections.clear();
}
Q_INVOKABLE void GraphModel::suspendNodesConnection(int nodeId1, int nodeId2){
    Node* node1Info {_nodeModel->getNode(nodeId1)};
    Node* node2Info {_nodeModel->getNode(nodeId2)};
    if(node1Info == nullptr || node2Info == nullptr){
        qWarning() << "Undefined node id ["<<nodeId1<<"] or ["<<nodeId2<<"]";
        return;
    }
    int wireId{getJointWire(nodeId1, nodeId2)};
    if(wireId == -1){
        qWarning() << "Nodes ["<<nodeId1<<"] and ["<<nodeId2<<"] are not connected";
        return;
    }
    if(suspendedConnections.contains({nodeId1, nodeId2}) || suspendedConnections.contains({nodeId2, nodeId1})){
        qWarning() << "The connection between nodes ["<<nodeId1<<"] and ["<<nodeId2<<"] has already been suspended";
        return;
    }
    suspendedConnections.insert({nodeId1, nodeId2});
    return;

}
Q_INVOKABLE void GraphModel::connectToRemoteNode(int nodeId, int nodeIdInOtherGraph, GraphModel* graph){
    if(this == graph){
        qWarning() << "It is impossible to connect a graph to itself.";
        return;
    }
    if(!nodesConnectedToOtherGraphs.contains(nodeId)){
        nodesConnectedToOtherGraphs.insert(nodeId, {});
    }
    nodesConnectedToOtherGraphs[nodeId].insert({graph, nodeIdInOtherGraph});

    if(!graph->nodesConnectedToOtherGraphs.contains(nodeIdInOtherGraph)){
        graph->nodesConnectedToOtherGraphs.insert(nodeIdInOtherGraph, {});
    }
    graph->nodesConnectedToOtherGraphs[nodeIdInOtherGraph].insert({this, nodeId});

    qDebug() << "Nodes between graphs are successfully connected";
}
bool GraphModel::isNodeExist(int nodeId){
    return _nodeModel->isNodeExist(nodeId);
}
int GraphModel::getJointWire(int nodeId1, int nodeId2){
    Node* n1 {_nodeModel->getNode(nodeId1)};
    Node* n2 {_nodeModel->getNode(nodeId2)};
    QSet<int> hashedConnections{n1->connectionIds.begin(), n1->connectionIds.end()};
    for(int& i: n2->connectionIds){
        if(hashedConnections.contains(i)){
            return i;
        }
    }
    return -1;
}
Q_INVOKABLE void GraphModel::activateNode(int nodeId){
    qDebug() << "Activating node [" << nodeId << "]";
    _nodeModel->setNodeActiveStatus(nodeId, true);
    // if(_nodeModel->setNodeActiveStatus(nodeId, true)){
    //     return;
    // }


    // }
    // for(auto& i: connectedGraphs){
    //     if(i->isNodeExist(nodeId)){
    //         i->activateNode(nodeId);
    //     }
    // }
    // if(graphName == "this"){
    // qDebug() << "Activating node [" << nodeId << "]" << Qt::endl;
    // _nodeModel->setNodeActiveStatus(nodeId, true);
    // } else {
    //     if(!connectedGraphs.contains(graphName)){
    //         qWarning() << "Unknown graph. The message was not sent." << Qt::endl;
    //         return;
    //     }
    //     qDebug() << "Message sent to graph ["<<graphName<<"] activate node [" << nodeId << "]" << Qt::endl;
    //     connectedGraphs[graphName]->_nodeModel->setNodeActiveStatus(nodeId, true);
    // }
}
Q_INVOKABLE void GraphModel::deactivateNode(int nodeId){
    // if(graphName == "this"){
    qDebug() << "Deactivating node [" << nodeId << "]";
     _nodeModel->setNodeActiveStatus(nodeId, false);
    // } else {
    //     if(!connectedGraphs.contains(graphName)){
    //         qWarning() << "Unknown graph. The message was not sent." << Qt::endl;
    //         return;
    //     }
    //     qDebug() << "Message sent to graph ["<<graphName<<"] deactivate node [" << nodeId << "]" << Qt::endl;
    //     connectedGraphs[graphName]->_nodeModel->setNodeActiveStatus(nodeId, false);
    // }
}
Q_INVOKABLE void GraphModel::setWireVisible(int nodeId1, int nodeId2, bool visible){
    if(nodeId1 == nodeId2){
        qWarning() << "The nodes must be different";
        return;
    }
    _wireModel->setVisible(getJointWire(nodeId1, nodeId2), visible);
    qWarning() << "There is no wire between nodes [] and []";
}
