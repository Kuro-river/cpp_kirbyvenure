#include "mygraphicsview.h"
#include"gamewidget.h"

myGraphicsView::myGraphicsView()

{}

void myGraphicsView::mousePressEvent(QMouseEvent *event)
{
    GameWidget::widget->mousePressEvent(event);
}

void myGraphicsView::mouseMoveEvent(QMouseEvent *event)
{
    GameWidget::widget->mouseMoveEvent(event);
}

void myGraphicsView::mouseReleaseEvent(QMouseEvent *event)
{
    GameWidget::widget->mouseReleaseEvent(event);
}
