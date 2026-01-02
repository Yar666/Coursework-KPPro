#ifndef WIRE_H
#define WIRE_H
#include <qpoint.h>
#include <QVector>

struct Wire
{
    int id;
    QPoint startPos;
    QPoint endPos;
    int startNodeId;
    int endNodeId;
    bool isVisible = true;
    bool isActive = false;
    bool forwardDirection = true;

};

// enum class PropagationDirection{
//     forward,
//     backward,
// };

// struct SingleWire
// {
//     int id;
//     QPoint startPos;
//     QPoint endPos;
//     int thickness;
//     bool isActive;
//     bool animationIsFinished;
//     PropagationDirection direction = PropagationDirection::forward;
//     QVector<int> children = {};
//     QVector<int> parents = {};
// };

#endif // WIRE_H
