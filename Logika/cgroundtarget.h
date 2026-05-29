#ifndef CGROUNDTARGET_H
#define CGROUNDTARGET_H

#include <QRandomGenerator>
#include <QElapsedTimer>

#include "cplayer.h"
#include "cobject.h"

enum TypeOfTarget {Tank, Truck, Car, AntiAir, Bunker, EnemyAircraft};

class CGroundTarget : public CObject       //w zaleznosci od tego jaki jest Type, taki jest cel
{
public:
    CGroundTarget(TypeOfTarget _t, double _s);

    virtual void update() override;

    double getAngle();
    double getdX();
    double getdY();
    double getSpeed();
    TypeOfTarget getType();

    void setdX(double _d);
    void setdY(double _d);
    void setSpeed(double _s);

    double getMySpeed(TypeOfTarget t);
    double getMyDistance(TypeOfTarget t);

    //timer
    double getTimeSinceLastShot();
    void restartTimeSinceLastShot();
    void startTimeSinceLastShot();

private:
    double speed;   //szybkość poruszania się, która jest zdefiniowana w CMap - jedna dla całego programu
    double angle;

    TypeOfTarget Type;

    QElapsedTimer timeSinceLastShot;                      //zachowuje czas oddani ostatniego strrzału

    double dX;
    double dY;

    double mySpeed;     //własna szybkość, każdy typ przeciwnika ma swoją
};

#endif // CGROUNDTARGET_H
