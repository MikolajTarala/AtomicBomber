#include "cbomb.h"

CBomb::CBomb(double _x, double _y, double _dx, double _dy, double _s)
{
    setPosition(_x, _y);

    speed = _s;
    dX = _dx;
    dY = _dy;
    g = 0.03;

    qDebug() << "New Bomb " << dX << " " << dY;
}

void CBomb::update()
{
    dY += g;
    setPosition(getX() + dX  * speed, getY() + dY  * speed);
    setAngle();

    if(getY() > 300)        //jak spadnie za nisko (czyli uderzy w ziemie) to usuwa - funkcja odziedziczona po CObject
        destroy();
}

void CBomb::setAngle()
{
    angle = std::atan2(dY, dX);
}

double CBomb::getAngle()
{
    return angle;
}