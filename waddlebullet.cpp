#include "waddlebullet.h"
#include "gamewidget.h"

#include "waddlebullet.h"
#include "gamewidget.h"

WaddleBullet::WaddleBullet(Waddle *_waddle, QPointF _dir, int _Attack, qreal _speed)
{
    mWaddle = _waddle;
    mAttackPoint = _Attack;
    mSpeed = _speed;

    this->setPixmap(QPixmap(":/icons/imgs/waddle_bullet.png")); // 用资源路径
    this->setScale(0.1);

    mPos = mWaddle->getCenterPos() - QPointF(this->pixmap().width() * scale() / 2,
                                             this->pixmap().height() * scale() / 2);
    this->setPos(mPos);

    mDir = Bullet::MouseDir;
    moveDir = _dir;


}

WaddleBullet::WaddleBullet(Waddle *_waddle, BulletDir _dir, int _Attack, qreal _speed)
{
    mWaddle = _waddle;
    mAttackPoint = _Attack;
    mSpeed = _speed;

    this->setPixmap(QPixmap(":/icons/imgs/waddle_bullet.png"));
    this->setScale(0.5);

    mPos = mWaddle->getCenterPos() - QPointF(this->pixmap().width() * scale() / 2,
                                             this->pixmap().height() * scale() / 2);
    this->setPos(mPos);

    mDir = _dir;


}

void WaddleBullet::BulletMove()
{
    QPointF playerPos = GameWidget::widget->getPlayer()->pos();  // 假设 getPlayer() 返回玩家对象指针
    qreal maxRange = 300;  // 最大飞行范围，可以根据需要调整

    // 判断子弹与玩家位置的距离
    if (QLineF(playerPos, this->pos()).length() > maxRange) {
        scene()->removeItem(this); // 移除子弹
        delete this; // 销毁子弹
        return; // 退出函数，避免进一步移动
    }

    // 根据方向更新子弹位置
    switch (mDir) {
    case DirN:
        this->moveBy(0, -getSpeed());
        break;
    case DirS:
        this->moveBy(0, getSpeed());
        break;
    case DirW:
        this->moveBy(-getSpeed(), 0);
        break;
    case DirE:
        this->moveBy(getSpeed(), 0);
        break;
    case DirNW:
        this->moveBy(-getSpeed() / sqrt(2), -getSpeed() / sqrt(2));
        break;
    case DirNE:
        this->moveBy(getSpeed() / sqrt(2), -getSpeed() / sqrt(2));
        break;
    case DirSW:
        this->moveBy(-getSpeed() / sqrt(2), getSpeed() / sqrt(2));
        break;
    case DirSE:
        this->moveBy(getSpeed() / sqrt(2), getSpeed() / sqrt(2));
        break;
    case MouseDir:
        this->moveBy(getSpeed() * getMoveDir().x(), getSpeed() * getMoveDir().y());
        break;
    }

    this->show();
}

