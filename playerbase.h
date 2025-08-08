#ifndef PLAYERBASE_H
#define PLAYERBASE_H

#include "gameobject.h"
#include "qpoint.h"
#include "qtmetamacros.h"
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QtGlobal>  // 添加这一行


class PlayerBase : public GameObject
{
    Q_OBJECT
public:
    PlayerBase();
    virtual ~PlayerBase();

    virtual void picUpdate() = 0;//更新图像
    virtual int getHP() = 0;//获取生命值
    virtual int getMaxHP() = 0;//获取最大生命值
    virtual qreal getSpeed() = 0;//获取速度
    virtual QPointF getPos() = 0;//获取位置
    virtual int getHPRecovery() = 0;//获取生命值恢复能力
    virtual int getRecoveryInterval() = 0;//获取生命值恢复间隔
    virtual void HPRecoverControl() = 0;//生命值恢复控制
    virtual void HPRecover() = 0;//
    virtual qreal getHPPlunder() = 0;
    virtual void canPlunder() = 0;
    //以下是攻击属性
    virtual int getAttackInterval() = 0;//获取攻击间隔
    virtual int getAttackPoint() = 0;//获取攻击力
    virtual int getDefence() = 0;//获取防御力
    virtual qreal getAttackRatio() = 0;//获取攻击倍率
    virtual int getAttackSpeed() = 0;//获取攻击速度
    virtual qreal getSpeedRatio() = 0;//获取移动速度倍率
    virtual qreal getEXPRatio() = 0;//获取经验倍率
    virtual int getRecessionIndex() = 0;//获取击退抗性
    virtual int getBloodAttack() = 0;//获取流血攻击
    virtual void playerShoot(QPointF _dir) = 0;//发射子弹
    virtual void setFaceDir(bool _fac) = 0;//设置面朝方向
    virtual bool getFaceDir() = 0;//获取面朝方向
    virtual void getHurt(int _attack) = 0;//受到伤害
    virtual void PlayerGetExp(int _val) = 0;//获取经验
    virtual int getPlayerExp() = 0;//获取当前经验
    virtual int getPlayerLevel() = 0;//获取玩家等级
    virtual void LevelBeUp() = 0;//升级
    virtual void getItem(int num) = 0;//获取道具
    virtual void resetPlayer() = 0;//重塑玩家
    //存档

    // 音效
    QMediaPlayer *SFXshoot = nullptr;//射击音效
    QAudioOutput *audiooutputShoot = nullptr;//射击音频输出
    QMediaPlayer *SFXhurt = nullptr;//受伤音效
    QAudioOutput *audiooutputHurt = nullptr;//受伤音频输出

    bool isInvincible = 0;//无敌状态
    QTimer* InvincibleTimer = nullptr;//无敌计时器

signals:
    void getExp();//获取经验
    void LevelUp();//升级
    void isHurt();//收到伤害
    void isDead();//死亡

protected:
    qreal mSpeed;//移动速度
    bool faceDir;//面朝方向
    int mHP;//生命值
    int maxHP;//最大生命值
    int mExp;//经验值
    int mLevel;//等级
    int mHPRecovery;//生命恢复值
    qreal mHPPlunder;//生命偷取比例
    int mAttackPoint;//攻击力
    int mDefence;//防御力
    qreal mAttackRatio;//攻击倍率
    int mAttackSpeed;//攻击速度
    qreal mSpeedRatio;//移动速度倍率
    qreal mEXPratio;//经验获取倍率
    int mBulletNum;//子弹数量
    int mExtraBullet;//额外子弹
    int InvincibleTimes;//无敌次数
    int recessionIndex;//击退抗性
    int bloodAttack;//流血攻击等级
    QTimer* HPRecoveryTimer;//生命恢复计时器
};

#endif // PLAYERBASE_H
