#include "enemydog.h"
#include "gamewidget.h"

enemyDog::enemyDog(PlayerBase* _player, int _HP, int _AttackPoint, qreal _Speed, int _exp)
    : EnemyBase(_player, _HP, _AttackPoint, _Speed, _exp)  // 修改参数类型为 PlayerBase*
{
    this->setPixmap(QPixmap(":/roles/imgs/roles/enemy3.png"));
    this->setScale(0.14);
    mNo = 3;

    skillTimer = new QTimer(this);
    skillTimer->start(2000);
    connect(skillTimer, &QTimer::timeout, this, &enemyDog::startSkill);

    // 设置特效音
    SFXplayer = new QMediaPlayer(this);
    audiooutput = new QAudioOutput(this);
    SFXplayer->setAudioOutput(audiooutput);
    SFXplayer->setSource(QUrl(":/sfx/sounds/bigSFX.MP3"));

    // 初始化技能冷却时间和计时器
    skillCooldown = 5000; // 5 秒冷却时间
    cooldownTimer = new QTimer(this);
    cooldownTimer->setSingleShot(true);
    connect(cooldownTimer, &QTimer::timeout, [this]() {
        skillTimer->start(2000); // 冷却结束后重新启动技能计时器
    });
}

enemyDog::~enemyDog()
{
    delete skillTimer;
    delete SFXplayer;
    delete audiooutput;
    delete cooldownTimer;
}

void enemyDog::setMirrorPixmap()
{
    EnemyBase::setMirrorPixmap();
}

void enemyDog::startSkill()
{
    if (!GameWidget::widget->isRunning) return;
    if (cooldownTimer->isActive()) return; // 如果在冷却中，不触发技能

    if (scale() < 0.5)
    {
        mSpeed *= 1.2;
        mAttackPoint *= 1.3;
        mHP /= 2;
        setScale(scale() + 0.03);
        if(mHP == 0) mHP = 1;
    }

    SFXplayer->play();
    cooldownTimer->start(skillCooldown); // 启动冷却计时器
}
