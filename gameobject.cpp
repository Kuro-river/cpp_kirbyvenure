#include "gameobject.h"
#include <QDebug>

GameObject::GameObject(QObject *parent)
    : QObject(parent), QGraphicsPixmapItem(nullptr)
{
    // 初始化默认属性
    setFlag(QGraphicsItem::ItemIsSelectable, false);
    setFlag(QGraphicsItem::ItemIsMovable, false);
    setCacheMode(QGraphicsItem::DeviceCoordinateCache);
}

GameObject::~GameObject()
{
    // 资源清理
}

QPointF GameObject::getCenterPos()
{
    return QPointF(
        pos().x() + (pixmap().width() * scale() / 2),
        pos().y() + (pixmap().height() * scale() / 2)
        );
}

void GameObject::setPixmap(const QPixmap &pixmap)
{
    QGraphicsPixmapItem::setPixmap(pixmap);
}

void GameObject::setPixmap(const QString &pixmapPath)
{
    QPixmap pixmap(pixmapPath);
    if (!pixmap.isNull()) {
        setPixmap(pixmap);
    } else {
        qWarning() << "Failed to load pixmap:" << pixmapPath;
    }
}

void GameObject::moveTo(const QPointF &pos)
{
    setPos(pos);
}

void GameObject::moveBy(qreal dx, qreal dy)
{
    QGraphicsPixmapItem::moveBy(dx, dy);
}

void GameObject::setScale(qreal scaleFactor)
{
    QGraphicsPixmapItem::setScale(scaleFactor);
}

qreal GameObject::getScale() const
{
    return QGraphicsPixmapItem::scale();
}

void GameObject::update()
{
    QGraphicsPixmapItem::update();
}
