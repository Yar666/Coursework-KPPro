#ifndef GRAPHMODEL_H
#define GRAPHMODEL_H
#include <QObject>
#include "nodemodel.h"
#include "wiremodel.h"
#include "remotenode.h"
class GraphModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(WireModel* wireModel READ wireModel CONSTANT)
    Q_PROPERTY(NodeModel* nodeModel READ nodeModel CONSTANT)
public:
    explicit GraphModel(QObject *parent = nullptr);

    Q_INVOKABLE WireModel* wireModel() const {return _wireModel;};
    Q_INVOKABLE NodeModel* nodeModel() const {return _nodeModel;};

    Q_INVOKABLE void addNode(int nodeId, QPoint position);
    Q_INVOKABLE void connectNodes(int nodeId1, int nodeId2);
    Q_INVOKABLE void suspendNodesConnection(int nodeId1, int nodeId2);
    Q_INVOKABLE void resumeNodesConnection(int nodeId1, int nodeId2);
    Q_INVOKABLE void resumeAllConnection();
    Q_INVOKABLE void connectToRemoteNode(int nodeId, int nodeIdInOtherGraph, GraphModel* graph);
    Q_INVOKABLE void activateNode(int nodeId);
    Q_INVOKABLE void deactivateNode(int nodeId);
    Q_INVOKABLE void setWireVisible(int nodeId1, int nodeId2, bool visible);
public slots:
    void onNodeStatusChanged(int nodeId, bool status);
    void onWireFullyAnimated(int wireId);
private:
    bool isNodeExist(int nodeId);
    int getJointWire(int nodeId1, int nodeId2);
private:
    QHash<int, QSet<RemoteNode>> nodesConnectedToOtherGraphs;
    WireModel* _wireModel;
    NodeModel* _nodeModel;
    QSet<QPair<int,int>> suspendedConnections;
};

#endif // GRAPHMODEL_H
