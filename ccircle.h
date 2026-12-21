#ifndef CCIRCLE_H
#define CCIRCLE_H
#pragma once

#include <QPointF>

class CCircle
{
public:
    explicit CCircle(QPointF center)
        : center_(center)
    {
    }

private:
    QPointF center_;
    static constexpr qreal kRadius = 30.0;
};
#endif // CCIRCLE_H
