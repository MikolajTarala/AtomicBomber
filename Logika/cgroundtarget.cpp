#include "cgroundtarget.h"

CGroundTarget::CGroundTarget(TypeOfTarget _t, double _s)
{
    Type = _t;
    speed = _s;

    mySpeed = getMySpeed(Type) + QRandomGenerator::global()->bounded(0, 5) / 20.0;      //pobiera predkosc i losuje o ile ją zmienić, żeby cele tego samego typu nie jechały tak samo szybko

    timeSinceLastShot.start();

    switch(Type)
    {
    case Bunker:
        setPosition(QRandomGenerator::global()->bounded(-590, 590), 300);       //jesli bunkier to losuje mu pozycję
        break;

    case EnemyAircraft:                                                         //jesli enemyaircraft to spawnuje go z prawej i niszczy z lewej
        setPosition(629, -200);
        setRotation(0);
        dX = -1;
        dY = 0;
        break;

    default:
        int r = QRandomGenerator::global()->bounded(2) == 0 ? -1 : 1;       //losuje 1 lub  -1, czlyi czy pojawi sie z lewej czy z prawej
        dX = r;
        dY = 0;
        setPosition(r * -629, 300);
        setRotation(0);
        break;
    }
}

double CGroundTarget::getMySpeed(TypeOfTarget t)                            //zwraca prędkość własną danego typu
{
    switch(t)
    {
    case Tank:
        return 0.4;

    case Truck:
        return 0.8;

    case Car:
        return 1.4;

    case AntiAir:
        return 1.0;

    case EnemyAircraft:
        return 1.0;

    default:
        return 0;
    }
}

double CGroundTarget::getMyDistance(TypeOfTarget t)     //zwraca odległość, w jakiej musi spaść bomba żeby obiekt danego typu sie zniszczyl
{
    switch(t)
    {
    case Bunker:
        return 300;

    case Tank:
        return 500;

    case Truck:
        return 600;

    case Car:
        return 2000;

    case AntiAir:
        return 2500;

    default:
        return 0;
    }
}

void CGroundTarget::update()
{
    switch(Type)
    {
    case Bunker:
        break;

    case EnemyAircraft:
        setPosition(getX() + dX * mySpeed * speed, getY() + dY * mySpeed * speed);
        setRotation(0);
        if(getX() < -630)
            destroy();
        break;

    default:
        if(getX() > 630 || getX() < -630)       //jeśli wyleci poza ekran to zawraca
        {
            dX *= -1;
            qDebug() << Type << " turned around";
        }
        setPosition(getX() + dX * mySpeed * speed, getY() + dY * mySpeed * speed);
        setRotation(0);
        break;
    }
}

//niżej same setery i getery

double CGroundTarget::getdX()
{
    return dX;
}

double CGroundTarget::getdY()
{
    return dY;
}

double CGroundTarget::getSpeed()
{
    return speed;
}

TypeOfTarget CGroundTarget::getType()
{
    return Type;
}

void CGroundTarget::setdX(double _d)
{
    dX = _d;
}

void CGroundTarget::setdY(double _d)
{
    dY = _d;
}

void CGroundTarget::setSpeed(double _s)
{
    speed = _s;
}

double CGroundTarget::getAngle()
{
    return angle;
}

double CGroundTarget::getTimeSinceLastShot()
{
    return timeSinceLastShot.elapsed();
}

void CGroundTarget::restartTimeSinceLastShot()
{
    timeSinceLastShot.restart();
}