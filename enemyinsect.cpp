#include "enemyinsect.h"
//#include "gamewidget.h"

// 修改构造函数参数类型为 PlayerBase*
enemyInsect::enemyInsect(PlayerBase* _player, int _HP, int _AttackPoint, qreal _Speed, int _exp)
    : EnemyBase(_player, _HP, _AttackPoint, _Speed, _exp)
{
    this->setPixmap(QPixmap(":/roles/imgs/roles/enemy1.png"));
    this->setScale(0.15);
    //expDropped = 33;
    mNo = 1;
}

void enemyInsect::setMirrorPixmap()
{
    EnemyBase::setMirrorPixmap();
}
