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

    const bool extendSelection =
        event->modifiers().testFlag(Qt::ControlModifier);

    if (!extendSelection) {
        for (std::size_t i = 0; i < circles_.size(); ++i) {
            circles_.at(i).setSelected(false);
        }
    }


    const QPointF click = event->position();

    for (std::size_t n = circles_.size(); n > 0; --n) {
        CCircle& circle = circles_.at(n - 1);

        if (circle.contains(click)) {
            circle.setSelected(extendSelection ? !circle.isSelected() : true);
            update();
            return;
        }
    }


    circles_.add(CCircle{click});
    update();

}
