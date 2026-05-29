#include "cobject.h"

CObject::CObject()
{

}

void CObject::setPosition(double _x, double _y)
{
    Fx = _x;
    Fy = _y;
}

double CObject::getX()
{
    return Fx;
}

double CObject::getY()
{
    return Fy;
}

void CObject::setRotation(double _r)
{
    FRotation = _r;
}

void CObject::setMap(CMap* _m)
{
    FMap = _m;
}

CMap* CObject::getMap()
{
    return FMap;
}

void CObject::destroy()
{
    toBeDestroyed = true;
}

bool CObject::shouldBeDestroyed()
{
    return toBeDestroyed;
}