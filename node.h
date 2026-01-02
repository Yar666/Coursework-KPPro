#ifndef NODE_H
#define NODE_H
#include <QPoint>
#include <QVector>
struct Node {
    int id;
    QPoint pos;
    bool isActive = false;
    QVector<int> connectionIds = {};
};
#endif // NODE_H
