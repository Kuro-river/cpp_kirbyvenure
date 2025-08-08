
// playerbase.cpp
#include "playerbase.h"
#include"bullet.h"
#include"gamewidget.h"

PlayerBase::PlayerBase()
{
    SFXshoot = new QMediaPlayer(this);
    audiooutputShoot = new QAudioOutput(this);
    SFXshoot->setAudioOutput(audiooutputShoot);
    SFXshoot->setSource(QUrl(":/sfx/sounds/effcet_sfx_playershoot.ogg"));

    SFXhurt = new QMediaPlayer(this);
    audiooutputHurt = new QAudioOutput(this);
    SFXhurt->setAudioOutput(audiooutputHurt);
    SFXhurt->setSource(QUrl(":/sfx/sounds/effect_hurt.Ogg"));

    InvincibleTimer = new QTimer(this);
    connect(InvincibleTimer, &QTimer::timeout, [this]() {
        isInvincible = 0;
    });

    HPRecoveryTimer = new QTimer(this);
    connect(HPRecoveryTimer, &QTimer::timeout, this, &PlayerBase::HPRecover);
}

PlayerBase::~PlayerBase()
{
    delete SFXshoot;
    delete audiooutputShoot;
    delete SFXhurt;
    delete audiooutputHurt;
    delete InvincibleTimer;
    delete HPRecoveryTimer;
}

