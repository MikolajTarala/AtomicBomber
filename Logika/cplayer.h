#ifndef CPLAYER_H
#define CPLAYER_H

#include <QPointF>

#include "cbomb.h"
#include "cobject.h"

class CPlayer : public CObject
{
public:
    CPlayer(double _s = 5, double _tS = 50);        //_tS - turnSpeed podawac w 0,1deg

    double getAngle();
    double getdX();
    double getdY();

    void update() override;

    void setTarget(QPointF p);
    void setMovement();
    void setAngle();

    bool collision();

private:
    QPointF target;

    double relativeAngle(double a, double b);

    double dX;
    double dY;
    int targetAngle;         //[0,1deg]     pozmieniałem kąty z double na int, bo ciężko jest zrobić warunek if(double == double) - coś się psuło, nie zwracało true dla wartości które powinny być takie same

    double turnSpeed;
    double speed;
    int angle;               //[0,1deg]
    bool isTarget;           //czy jest cel
};

#endif // CPLAYER_H
