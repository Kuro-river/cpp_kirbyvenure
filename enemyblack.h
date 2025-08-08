#ifndef ENEMYBLACK_H
#define ENEMYBLACK_H

#include "enemybase.h"

class enemyBlack : public EnemyBase
{
public:
    enemyBlack(PlayerBase* _player, int _HP, int _AttackPoint, qreal _Speed, int _exp);

    void setMirrorPixmap();

    void startSkill();

private:
    int cnt = 0;
    int skillCnt = 0;
};

#endif // ENEMYBLACK_H
