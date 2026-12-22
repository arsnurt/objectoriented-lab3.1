#include "widget.h"
#include <QPainter>
#include <QMouseEvent>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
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
void Widget::mousePressEvent(QMouseEvent* event)
{
    if (event->button() != Qt::LeftButton) {
        QWidget::mousePressEvent(event);
        return;
    }

    const QPointF click = event->position();

    for (std::size_t i = 0; i < circles_.size(); ++i) {
        if (circles_.at(i).contains(click)) {
            return;
        }
    }

    circles_.add(CCircle{click});
    update();

}
