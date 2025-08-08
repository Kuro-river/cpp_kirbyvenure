#ifndef ENEMYORANGE_H
#define ENEMYORANGE_H

#include "enemybase.h"

class enemyOrange: public EnemyBase
{
public:
    // 修改构造函数参数类型为 PlayerBase*
    enemyOrange(PlayerBase* _player, int _HP, int _AttackPoint, qreal _Speed, int _exp);

    void setMirrorPixmap();

    void startSkill();
    //   :/roles/img/roles/chimera2.png
};

#endif // ENEMYCHIMERA_H
