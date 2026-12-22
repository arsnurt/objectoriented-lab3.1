#include "widget.h"
#include <QPainter>
#include <QMouseEvent>
#include <vector>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    setFocusPolicy(Qt::StrongFocus);
    setWindowTitle(QStringLiteral("Lab 3.1 — All hits [Space]"));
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

    std::vector<std::size_t> hits;
    bool allSelected = true;

    for (std::size_t n = circles_.size(); n > 0; --n) {
        const std::size_t index = n - 1;
        const CCircle& circle = circles_.at(index);

        if (circle.contains(click)) {
            hits.push_back(index);
            allSelected = allSelected && circle.isSelected();

            if (!selectAllHits_) {
                break;
            }
        }
    }

    if (hits.empty()) {
        circles_.add(CCircle{click});
    } else {
        const bool select = !extendSelection || !allSelected;
        for (std::size_t index : hits) {
            circles_.at(index).setSelected(select);
        }
    }


    update();


}

void Widget::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Delete || event->key() == Qt::Key_Backspace) {
        circles_.removeIf([](const CCircle& circle) {
            return circle.isSelected();
        });

        update();
        event->accept();
        return;
    }

    if (event->key() != Qt::Key_Space) {
        QWidget::keyPressEvent(event);
        return;
    }

    if (!event->isAutoRepeat()) {
        selectAllHits_ = !selectAllHits_;

        setWindowTitle(selectAllHits_
                           ? QStringLiteral("Lab 3.1 — All hits [Space]")
                           : QStringLiteral("Lab 3.1 — Topmost hit [Space]"));
    }

    event->accept();
}
