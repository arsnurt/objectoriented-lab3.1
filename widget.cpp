#include "widget.h"
#include <QPainter>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    circles_.add(CCircle{QPointF{80, 80}});
    circles_.add(CCircle{QPointF{130, 120}});
}

Widget::~Widget() = default;

void Widget::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.setPen(Qt::red);
    for (std::size_t i = 0; i < circles_.size(); ++i) {
        circles_.at(i).draw(painter);
    }
}
