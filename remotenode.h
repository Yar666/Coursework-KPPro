#ifndef REMOTENODE_H
#define REMOTENODE_H
#include <QSet>
class GraphModel;
struct RemoteNode{
    GraphModel* otherGraph;
    int nodeId;
    bool operator==(const RemoteNode& other) const {
        return otherGraph==other.otherGraph && nodeId==other.nodeId;
    }
};
inline uint qHash(const RemoteNode &n, uint seed = 0) noexcept {
    return qHash(QPair<GraphModel*, int>(n.otherGraph, n.nodeId), seed);
}
#endif // REMOTENODE_H
