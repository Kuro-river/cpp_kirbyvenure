#ifndef ENEMYBIG_H
#define ENEMYBIG_H

#include "enemybase.h"
#include "playerbase.h"  // 包含 PlayerBase 头文件

class enemyDog : public EnemyBase
{
public:
    enemyDog(PlayerBase* _player, int _HP, int _AttackPoint, qreal _Speed, int _exp);  // 修改参数类型为 PlayerBase*
    ~enemyDog();

    void setMirrorPixmap();
    void startSkill();

private:
    int skillCooldown; // 技能冷却时间
    QTimer* cooldownTimer; // 冷却计时器
};

#endif // ENEMYBIG_H
