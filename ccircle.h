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
        painter.setPen(selected_ ? Qt::red : Qt::gray);

        painter.drawEllipse(center_, kRadius, kRadius);
    }

    bool contains(QPointF point) const
    {
        const qreal dx = point.x() - center_.x();
        const qreal dy = point.y() - center_.y();

        return dx * dx + dy * dy <= kRadius * kRadius;
    }
    void setSelected(bool selected)
    {
        selected_ = selected;
    }
    bool isSelected() const
    {
        return selected_;
    }


private:
    QPointF center_;
    bool selected_ = false;
    static constexpr qreal kRadius = 30.0;
};
#endif // CCIRCLE_H
