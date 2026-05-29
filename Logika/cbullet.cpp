#include "cbullet.h"

CBullet::CBullet(CPlayer* _p, double _x, double _y, double _s)
{
    Player = _p;
    setPosition(_x, _y);
    speed = _s * 4;

    angle = std::atan2(Player->getY() - getY() + 50 * Player->getdY(), Player->getX() - getX() + 50 * Player->getdX()) / 3.14 * 180;          //kąt między obecną pozycją a pozycją samolotu za 2 ticki
    qDebug() << angle;

    dX = std::cos(angle * 3.14 / 180);      //mozna zamienic na M_PI albo jakis inny const
    dY = std::sin(angle * 3.14 / 180);
}

void CBullet::update()
{
    if(rangeLeft)
        if(distToPlayer() < 100)
            destroyPlayer();
        else
            setPosition(getX() + dX * speed, getY() + dY * speed);
    else
        destroy();

    rangeLeft--;
}

double CBullet::distToPlayer()
{
    return (Player->getX() - getX()) * (Player->getX() - getX()) + (Player->getY() - getY()) * (Player->getY() - getY());   //kwadrat dystansu do gracza
}

double CBullet::getAngle()
{
    return angle;
}

void CBullet::destroyPlayer()
{
    Player->destroy();
    qDebug() << "Bullet hits player";

    destroy();
}

CBullet::~CBullet()
{
    if(distToPlayer() < 100)                 //jak jest odpowiednio blisko to niszczy gracza
        destroyPlayer();
}
