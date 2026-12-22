#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include "ccircle.h"
#include "cstorage.h"

class Widget : public QWidget
{
    Q_OBJECT
    CStorage<CCircle> circles_;
    bool selectAllHits_ = true;

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;


public:
    explicit Widget(QWidget *parent = nullptr);
    ~Widget() override;
};
#endif // WIDGET_H
