#ifndef CBULLET_H
#define CBULLET_H

#include "cobject.h"
#include "cplayer.h"

class CBullet : public CObject
{
public:
    CBullet(CPlayer* _p, double _x, double _y, double _s);

    void update() override;

    double getAngle();
    double distToPlayer();
    void destroyPlayer();

    ~CBullet();
private:
    double speed;
    double angle;
    double dX;
    double dY;

    int rangeLeft = 25;  //ile jeszcze ma lecieć przed wybuchem
    CPlayer* Player;
};

#endif // CBULLET_H
