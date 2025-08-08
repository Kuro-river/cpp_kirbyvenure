#include "waddle.h"
#include "gamewidget.h"
#include "enemybase.h"
#include"waddlebullet.h"

int Waddle::pixStatus = 0;

Waddle::Waddle()
{
    setPixmap(QPixmap(":/roles/img/roles/waddle.png"));
    setScale(0.01);
    mSpeed = 1; // 移动速度慢一点
    mHP = 8;    // 生命值高
    maxHP = 8;
    mAttackPoint = 3; // 攻击力高
    mBulletNum = 0;
    mExtraBullet = 0;
    mHPRecovery = 0;
    mHPPlunder = 0;
    mDefence = 0;
    mAttackRatio = 0;
    mAttackSpeed = 0;
    mSpeedRatio = 0;
    mEXPratio = 0;
    mExp = 0;
    mLevel = 1;
    InvincibleTimes = 0;
    recessionIndex = 0;
    bloodAttack = 0;


}

Waddle::~Waddle()
{
    delete attackTimer;
}

void Waddle::picUpdate()
{
    QString address = ":/roles/imgs/roles/player_waddle";
    address += QString::number((pixStatus) / 7 + 1);
    if (isInvincible) address += "-invincible";
    if (getFaceDir()) address += "-mir";
    address += ".png";

    QPixmap rawPixmap(address);
    if (rawPixmap.isNull()) {
        qDebug() << "[picUpdate] Failed to load:" << address;
        return;
    }

    QPixmap scaledPixmap = rawPixmap.scaled(1000, 1000, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    this->setPixmap(scaledPixmap);

    pixStatus++;
    pixStatus %= 21;
}



int Waddle::getHP()
{
    return mHP;
}

int Waddle::getMaxHP()
{
    return maxHP;
}

qreal Waddle::getSpeed()
{
    return mSpeed;
}

QPointF Waddle::getPos()
{
    return pos();
}

int Waddle::getAttackInterval()
{
    qreal _attackSpeed = mAttackSpeed;
    _attackSpeed /= 100;
    qreal deltaT = GameDefine::OriginalAttackInterval * pow(0.5,_attackSpeed);
    return (int)deltaT < GameDefine::LimitedAttackInterval ? GameDefine::LimitedAttackInterval : (int)deltaT;
}

int Waddle::getHPRecovery()
{
    return mHPRecovery;
}

int Waddle::getRecoveryInterval()
{
    qreal _Recovery = mHPRecovery;
    _Recovery /= 8;
    qreal deltaT = 10000 * pow(0.5, _Recovery);
    return (int)deltaT;
}

void Waddle::HPRecoverControl()
{
    if (mHPRecovery > 0)
    {
        HPRecoveryTimer->start(getRecoveryInterval());
    }
    else
    {
        HPRecoveryTimer->stop();
    }
}

void Waddle::HPRecover()
{
    if (!GameWidget::widget->isRunning || mHP == maxHP) return;
    mHP++;
    GameWidget::widget->resetHPBar();
}

qreal Waddle::getHPPlunder()
{
    return mHPPlunder;
}

void Waddle::canPlunder()
{
    int x = QRandomGenerator::global()->bounded(0, 100);
    if (x < mHPPlunder * 100 && mHP < maxHP)
    {
        mHP += 1;
    }
}

int Waddle::getAttackPoint()
{
    return mAttackPoint;
}

int Waddle::getDefence()
{
    return mDefence;
}

qreal Waddle::getAttackRatio()
{
    return mAttackRatio;
}

int Waddle::getAttackSpeed()
{
    return mAttackSpeed;
}

qreal Waddle::getSpeedRatio()
{
    return mSpeedRatio;
}

qreal Waddle::getEXPRatio()
{
    return mEXPratio;
}

int Waddle::getRecessionIndex()
{
    return recessionIndex;
}

int Waddle::getBloodAttack()
{
    return bloodAttack;
}

void Waddle::playerShoot(QPointF _dir)
{
    int _attack = (int)(getAttackPoint() * (1 + getAttackRatio()));  // 计算攻击力
    if (_attack < 1) _attack = 1;

    // 获取玩家位置
    QPointF playerPos = this->pos();  // 假设 Waddle 类继承自 QGraphicsItem 或 QWidget，拥有 pos() 函数

    // 发射四个子弹 (上、下、左、右)
    QPointF dirUp(0, -1);     // 向上
    QPointF dirDown(0, 1);    // 向下
    QPointF dirLeft(-1, 0);   // 向左
    QPointF dirRight(1, 0);   // 向右

    // 根据角色位置和方向，生成四个子弹
    auto* playerBTUp = new WaddleBullet(this, dirUp, _attack,6);
    playerBTUp->setPos(playerPos);  // 设置子弹位置为角色位置
    GameWidget::widget->getGameScene().addItem(playerBTUp);
    GameWidget::widget->mBulletList.append(playerBTUp);
    playerBTUp->setZValue(0.9);

    auto* playerBTDown = new WaddleBullet(this, dirDown, _attack,6);
    playerBTDown->setPos(playerPos);
    GameWidget::widget->getGameScene().addItem(playerBTDown);
    GameWidget::widget->mBulletList.append(playerBTDown);
    playerBTDown->setZValue(0.9);

    auto* playerBTLeft = new WaddleBullet(this, dirLeft, _attack,6);
    GameWidget::widget->getGameScene().addItem(playerBTLeft);
    GameWidget::widget->mBulletList.append(playerBTLeft);
    playerBTLeft->setZValue(0.9);

    auto* playerBTRight = new WaddleBullet(this, dirRight, _attack,6);
    playerBTRight->setPos(playerPos);
    GameWidget::widget->getGameScene().addItem(playerBTRight);
    GameWidget::widget->mBulletList.append(playerBTRight);
    playerBTRight->setZValue(0.9);

    // 播放射击音效
    SFXshoot->setSource(QUrl(":/sfx/sounds/effcet_sfx_playershoot.ogg"));
    SFXshoot->play();
}

void Waddle::setFaceDir(bool _fac)
{
    faceDir = _fac;
}

bool Waddle::getFaceDir()
{
    return faceDir;
}

void Waddle::getHurt(int _attack)
{
    qreal defen = mDefence;
    defen /= 8;//免伤计算
    int oriHP = mHP;
    mHP -= (int)(_attack *  pow(0.5,defen))==0 ? 1 : (int)(_attack *  pow(0.5,defen));

    if(mHP <=0 && InvincibleTimes > 0)
    {
        InvincibleTimes -= 1;
        mHP = 0;
        mHP += maxHP * 0.8;
        SFXhurt->setSource(QUrl(":/sfx/sounds/effect_hurt.Ogg"));
        audiooutputHurt->setVolume(1);
        SFXhurt->play();
    }
    else if(oriHP - mHP  >= 3)
    {
        SFXhurt->setSource(QUrl(":/sfx/sounds/effect_hurt.Ogg"));
        audiooutputHurt->setVolume(0.5);
        SFXhurt->play();
    }
}

void Waddle::PlayerGetExp(int _val)
{
    mExp += (int)(_val * (1+getEXPRatio()));
}

int Waddle::getPlayerExp()
{
    return mExp;
}

int Waddle::getPlayerLevel()
{
    return mLevel;
}

void Waddle::LevelBeUp()
{
    mLevel++;
    mExp -= 100;
    mHP++;
    maxHP++;
}

void Waddle::getItem(int num)
{
    switch(num)
    {
    case 0:
    {
        mHP += 3;
        maxHP += 3;
        mDefence += 2;
        mSpeedRatio -= 0.05;
        InvincibleTimes += 1;
        break;
    }
    case 1:
    {
        mEXPratio += 0.1;
        mHPRecovery += 2;
        break;
    }
    case 2:
    {
        mAttackPoint += 2;
        mAttackRatio += 0.05;
        break;
    }
    case 3:
    {
        mBulletNum += 1;
        mHP -= 5;
        maxHP -= 5;
        if(mHP <= 0)
        {
            mHP = 1;
        }
        if(maxHP <= 0)
        {
            maxHP = 1;
        }
        mDefence -= 3;
        break;
    }
    case 4:
    {
        mAttackPoint += 1;
        mHP += 2;
        maxHP += 2;
        break;
    }
    case 5:
    {
        mAttackPoint += 2;
        mHP += 2;
        maxHP += 2;
        mDefence += 2;
        break;
    }
    case 6:
    {
        mAttackSpeed += 10;
        mHPRecovery += 2;
        mSpeedRatio += 0.03;
        break;
    }
    case 7://柠檬水
    {
        mSpeedRatio += 0.05;
        mHPPlunder += 0.05;
        break;
    }
    case 8:
    {
        mAttackPoint += 2;
        mDefence -= 1;
        mHPPlunder += 0.05;
        break;
    }
    case 9:
    {
        mHP += 3;
        maxHP += 3;
        mHPRecovery += 3;
        mAttackRatio += 0.05;
        break;
    }
    case 10:
    {
        mAttackPoint += 5;
        mAttackRatio += 0.1;
        mAttackSpeed += 10;
        break;
    }
    case 11:
    {
        mEXPratio += 0.15;
        mAttackRatio += 0.05;
        break;
    }
    case 12:
    {
        mAttackPoint += 3;
        mAttackSpeed += 15;
        mDefence -= 2;
        break;
    }
    case 13:
    {
        mDefence += 5;
        mEXPratio -= 0.1;
        break;
    }
    case 14:
    {
        mHP += 4;
        maxHP +=4;
        mHPRecovery += 2;
        break;
    }
    case 15:
    {
        mEXPratio += 0.1;
        mHP += 1;
        maxHP += 1;
        mDefence += 1;
        break;
    }
    case 16:
    {
        mEXPratio += 0.2;
        mAttackSpeed += 10;
        break;
    }
    case 17:
    {
        mAttackRatio += 0.1;
        mHP += 5;
        maxHP += 5;
        mSpeedRatio -= 0.05;
        break;
    }
    case 18:
    {
        mAttackSpeed += 10;
        mDefence += 2;
        break;
    }
    case 19:
    {
        mAttackRatio -= 0.1;
        mExtraBullet += 2;
        mAttackSpeed -= 20;
        break;
    }
    case 20:
    {
        mAttackSpeed += 5;
        mHP += 2;
        maxHP += 2;
        mHPRecovery += 3;
        break;
    }
    case 21:
    {
        mAttackRatio += 0.1;
        mHP += 2;
        maxHP += 2;
        mSpeedRatio += 0.05;
        break;
    }
    case 22:
    {
        bloodAttack += 1;
        mAttackPoint -= 10;
        mAttackRatio -= 0.5;
        mHPPlunder += 0.1;
        break;
    }
    case 23:
    {
        recessionIndex += 1;
        mEXPratio -= 0.2;
        mDefence += 3;
        break;
    }


    }
}

void Waddle::resetPlayer()
{
    setPixmap(QPixmap(":/roles/img/roles/waddle.png"));
    mSpeed = 1;
    mHP = 8;
    maxHP = 8;
    mAttackPoint = 3;
    mBulletNum = 0;
    mExtraBullet = 0;
    mHPRecovery = 0;
    mHPPlunder = 0;
    mDefence = 0;
    mAttackRatio = 0;
    mAttackSpeed = 0;
    mSpeedRatio = 0;
    mEXPratio = 0;
    mExp = 0;
    mLevel = 1;
    InvincibleTimes = 0;
    recessionIndex = 0;
    bloodAttack = 0;

    HPRecoveryTimer->stop();
}


