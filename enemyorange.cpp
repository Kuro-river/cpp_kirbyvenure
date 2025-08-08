#include "enemyorange.h"
#include "gamewidget.h"

// 修改构造函数参数类型为 PlayerBase*
enemyOrange::enemyOrange(PlayerBase* _player, int _HP, int _AttackPoint, qreal _Speed, int _exp)
    : EnemyBase(_player, _HP, _AttackPoint, _Speed, _exp)
{
    this->setPixmap(QPixmap(":/roles/imgs/roles/enemy2.png"));
    this->setScale(0.18);
    //expDropped = 50;
    mNo = 2;

    skillTimer = new QTimer(this);

    skillTimer->start(3000);
    connect(skillTimer, &QTimer::timeout, this, &enemyOrange::startSkill);
    // connect(GameWidget::widget, &GameWidget::gamePause, skillTimer, &QTimer::stop);
    // connect(GameWidget::widget, &GameWidget::gameContinue, [this](){
    //     skillTimer->start(3000);
    // });

    //设置特效音
    SFXplayer = new QMediaPlayer(this);
    audiooutput = new QAudioOutput(this);
    audiooutput->setVolume(0.8);
    SFXplayer->setAudioOutput(audiooutput);
    SFXplayer->setSource(QUrl(":/sfx/sounds/orangeSFX.MP3"));
}

void enemyOrange::setMirrorPixmap()
{
    EnemyBase::setMirrorPixmap();
}

void enemyOrange::startSkill()
{
    if (!GameWidget::widget->isRunning) return;
    for (int i = 0; i < 50; i++)
    {
        this->enemyMove();
    }
    SFXplayer->play();
}
