#ifndef WADDLEBULLET_H
#define WADDLEBULLET_H

#include "bullet.h"
#include "waddle.h"

class WaddleBullet : public Bullet
{
public:
    WaddleBullet(Waddle *_waddle, QPointF _dir, int _Attack, qreal _speed = 4);
    WaddleBullet(Waddle *_waddle, BulletDir _dir, int _Attack, qreal _speed = 4);
    ~WaddleBullet() {}
    void BulletMove(); // 移动


private:
    Waddle* mWaddle;
    void PlaySound();

};

#endif // WADDLEBULLET_H
