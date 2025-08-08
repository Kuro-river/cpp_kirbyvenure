#ifndef WADDLE_H
#define WADDLE_H

#include "playerbase.h"


class Waddle : public PlayerBase
{
    Q_OBJECT
public:
    Waddle();
    ~Waddle();

    void picUpdate() override;
    int getHP() override;
    int getMaxHP() override;
    qreal getSpeed() override;
    QPointF getPos() override;
    int getAttackInterval() override;
    int getHPRecovery() override;
    int getRecoveryInterval() override;
    void HPRecoverControl() override;
    void HPRecover() override;
    qreal getHPPlunder() override;
    void canPlunder() override;
    int getAttackPoint() override;
    int getDefence() override;
    qreal getAttackRatio() override;
    int getAttackSpeed() override;
    qreal getSpeedRatio() override;
    qreal getEXPRatio() override;
    int getRecessionIndex() override;
    int getBloodAttack() override;
    void playerShoot(QPointF _dir) override;
    void setFaceDir(bool _fac) override;
    bool getFaceDir() override;
    void getHurt(int _attack) override;
    void PlayerGetExp(int _val) override;
    int getPlayerExp() override;
    int getPlayerLevel() override;
    void LevelBeUp() override;
    void getItem(int num) override;
    void resetPlayer() override;

private:
    static int pixStatus;
    QTimer* attackTimer;

};

#endif // WADDLE_H
