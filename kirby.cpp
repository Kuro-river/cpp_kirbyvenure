#include "kirby.h"
#include "kirbybullet.h"
#include "gamewidget.h"

int Kirby::pixStatus = 0;

Kirby::Kirby()
{
    setPixmap(QPixmap(":/roles/imgs/roles/player_kirby.png"));
    setScale(0.01);
    mSpeed = 3; // 移动速度快一点
    mHP = 3;    // 生命值低一点
    maxHP = 3;
    mAttackPoint = 1; // 攻击力低一点
    mBulletNum = 1;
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

Kirby::~Kirby()
{
}

void Kirby::picUpdate()
{
    QString address = ":/roles/imgs/roles/player_kirby";
    address += std::to_string((pixStatus) / 7 + 1);
    if (isInvincible) address += "-invincible";
    if (getFaceDir()) address += "-mir";
    address += ".png";

    QPixmap rawPixmap(address);
    if (rawPixmap.isNull()) {
        qDebug() << "[picUpdate] Failed to load:" << address;
        return;
    }

    QPixmap scaledPixmap = rawPixmap.scaled(600, 600, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    this->setPixmap(scaledPixmap);

    pixStatus++;
    pixStatus %= 21;
}

int Kirby::getHP()
{
    return mHP;
}

int Kirby::getMaxHP()
{
    return maxHP;
}

qreal Kirby::getSpeed()
{
    return mSpeed;
}

QPointF Kirby::getPos()
{
    return pos();
}

int Kirby::getAttackInterval()
{
    qreal _attackSpeed = mAttackSpeed;
    _attackSpeed /= 80;
    qreal deltaT = GameDefine::OriginalAttackInterval * pow(0.5, _attackSpeed);
    return (int)deltaT < GameDefine::LimitedAttackInterval ? GameDefine::LimitedAttackInterval : (int)deltaT;
}

int Kirby::getHPRecovery()
{
    return mHPRecovery;
}

int Kirby::getRecoveryInterval()
{
    qreal _Recovery = mHPRecovery;
    _Recovery /= 8;
    qreal deltaT = 10000 * pow(0.5, _Recovery);
    return (int)deltaT;
}

void Kirby::HPRecoverControl()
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

void Kirby::HPRecover()
{
    if (!GameWidget::widget->isRunning || mHP == maxHP) return;
    mHP++;
    GameWidget::widget->resetHPBar();
}

qreal Kirby::getHPPlunder()
{
    return mHPPlunder;
}

void Kirby::canPlunder()
{
    int x = QRandomGenerator::global()->bounded(0, 100);
    if (x < mHPPlunder * 100 && mHP < maxHP)
    {
        mHP += 1;
    }
}

int Kirby::getAttackPoint()
{
    return mAttackPoint;
}

int Kirby::getDefence()
{
    return mDefence;
}

qreal Kirby::getAttackRatio()
{
    return mAttackRatio;
}

int Kirby::getAttackSpeed()
{
    return mAttackSpeed;
}

qreal Kirby::getSpeedRatio()
{
    return mSpeedRatio;
}

qreal Kirby::getEXPRatio()
{
    return mEXPratio;
}

int Kirby::getRecessionIndex()
{
    return recessionIndex;
}

int Kirby::getBloodAttack()
{
    return bloodAttack;
}

void Kirby::playerShoot(QPointF _dir)
{
    int _attack =  (int)(getAttackPoint() * (1+getAttackRatio()));//攻击力计算
    if(_attack < 1) _attack = 1;
    qDebug()<<_attack;

    //主子弹

    for(int i=0;i<mBulletNum;i++)
    {
        auto* playerBT = new KirbyBullet(this,_dir,_attack,10);
        GameWidget::widget->getGameScene().addItem(playerBT);
        GameWidget::widget->mBulletList.append(playerBT);
        playerBT->setZValue(0.9);
        for(int j=0;j<5 * i;j++)
        {
            playerBT->BulletMove();
            //SFXplayer->play();
        }
    }


    //额外散射子弹
    int _extraNum = mExtraBullet / 2;
    int _extraAttack = _attack/2;
    if(_extraAttack < 1) _extraAttack = 1;
    if(mExtraBullet > 4)
    {
        _extraNum = 2;
        _extraAttack *= pow(1.2,mExtraBullet/2 - 2);
    }
    for(int i=0;i<_extraNum;i++)
    {
        // QPointF dirUpper(_dir.x()*0.996-_dir.y()*0.087,
        //                  _dir.y()*0.996+_dir.x()*0.087);
        // QPointF dirLower(_dir.x()*0.996+_dir.y()*0.087,
        //                  _dir.y()*0.996-_dir.x()*0.087);
        QPointF dirUpper(_dir.x()*0.966-_dir.y()*0.259,
                         _dir.y()*0.966+_dir.x()*0.259);
        QPointF dirLower(_dir.x()*0.966+_dir.y()*0.259,
                         _dir.y()*0.966-_dir.x()*0.259);
        auto* playerBTUpper = new KirbyBullet(this,dirUpper,_extraAttack);
        GameWidget::widget->getGameScene().addItem(playerBTUpper);
        GameWidget::widget->mBulletList.append(playerBTUpper);
        playerBTUpper->setZValue(0.9);

        auto* playerBTLower = new KirbyBullet(this,dirLower,_extraAttack);
        GameWidget::widget->getGameScene().addItem(playerBTLower);
        GameWidget::widget->mBulletList.append(playerBTLower);
        playerBTLower->setZValue(0.9);
        for(int j=0;j<5 * i;j++)
        {
            playerBTUpper->BulletMove();
            playerBTLower->BulletMove();
            //SFXplayer->play();
        }

    }
    SFXshoot->setSource(QUrl(":/sfx/sounds/effcet_sfx_playershoot.ogg"));
    SFXshoot->play();
}

void Kirby::setFaceDir(bool _fac)
{
    faceDir = _fac;
}

bool Kirby::getFaceDir()
{
    return faceDir;
}

void Kirby::getHurt(int _attack)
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

void Kirby::PlayerGetExp(int _val)
{
    mExp += (int)(_val * (1+getEXPRatio()));
}

int Kirby::getPlayerExp()
{
    return mExp;
}

int Kirby::getPlayerLevel()
{
    return mLevel;
}

void Kirby::LevelBeUp()
{
    mLevel++;
    mExp -= 100;
    mHP++;
    maxHP++;
}

void Kirby::getItem(int num)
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

void Kirby::resetPlayer()
{
    setPixmap(QPixmap(":/roles/img/roles/kirby.png"));
    mSpeed = 3;
    mHP = 3;
    maxHP = 3;
    mAttackPoint = 1;
    mBulletNum = 1;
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
