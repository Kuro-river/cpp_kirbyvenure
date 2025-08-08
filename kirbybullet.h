#ifndef KIRBYBULLET_H
#define KIRBYBULLET_H

#include"bullet.h"
#include"kirby.h"

class KirbyBullet : public Bullet
{
public:
    KirbyBullet(Kirby *_kirby,QPointF _dir,int _Attack, qreal _speed = 8);
    KirbyBullet(Kirby *_kirby,BulletDir _dir,int _Attack, qreal _speed = 8);
    ~KirbyBullet()
    {
        //if(pix != nullptr) delete pix;
        //qDebug() << "pix released";
    }


private:
    Kirby* mkirby;
    void PlaySound();

};

#endif // PLAYERBULLET_H
