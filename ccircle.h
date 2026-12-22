#ifndef CCIRCLE_H
#define CCIRCLE_H
#pragma once

#include <QPointF>
#include <QPainter>

class CCircle
{
public:
    explicit CCircle(QPointF center)
        : center_(center)
    {
    }

    void draw(QPainter& painter) const
    {
        painter.drawEllipse(center_, kRadius, kRadius);
    }


private:
    QPointF center_;
    static constexpr qreal kRadius = 30.0;
};
#endif // CCIRCLE_H
