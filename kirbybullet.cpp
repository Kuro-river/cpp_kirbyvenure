#include "kirbybullet.h"
#include"gamewidget.h"


KirbyBullet::KirbyBullet(Kirby *_kirby, QPointF _dir,int _Attack, qreal _speed)
{
    mkirby = _kirby;
    mAttackPoint = _Attack;
    //qDebug()<<mAttackPoint;
    mSpeed = _speed;

    this->setPixmap(QPixmap(":/icons/imgs/kirby_bullet.png"));
    this->setScale(0.1);
    mPos = mkirby->getCenterPos() - QPointF(this->pixmap().width()*scale()/2,this->pixmap().height()*scale()/2);
    this->setPos(mPos);


    mDir = Bullet::MouseDir;
    moveDir = _dir;

}

KirbyBullet::KirbyBullet(Kirby *_kirby, BulletDir _dir, int _Attack, qreal _speed)
{
    mkirby = _kirby;
    mAttackPoint = _Attack;
    qDebug()<<mAttackPoint;
    mSpeed = _speed;
    //mSpeed = 3;

    this->setPixmap(QPixmap(":/icons/imgs/kirby_bullet.png"));
    this->setScale(0.1);
    mPos = mkirby->getCenterPos() - QPointF(this->pixmap().width()*scale()/2,this->pixmap().height()*scale()/2);
    this->setPos(mPos);


    mDir = _dir;
}
