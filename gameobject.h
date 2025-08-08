#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

#include <QObject>
#include <QPointF>
#include <QPixmap>
#include <QGraphicsPixmapItem>

class GameObject : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT

public:
    explicit GameObject(QObject *parent = nullptr);
    virtual ~GameObject();

    // 获取对象中心位置（用于碰撞检测和坐标计算）
    QPointF getCenterPos();

    // 设置图像（支持缩放和路径）
    void setPixmap(const QPixmap &pixmap);
    void setPixmap(const QString &pixmapPath);

    // 通用移动方法
    void moveTo(const QPointF &pos);
    void moveBy(qreal dx, qreal dy);

    // 缩放控制
    void setScale(qreal scaleFactor);
    qreal getScale() const;

protected:
    // 可被子类重写的更新方法
    virtual void update();
};

#endif // GAMEOBJECT_H
