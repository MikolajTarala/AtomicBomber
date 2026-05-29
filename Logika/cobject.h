#ifndef COBJECT_H
#define COBJECT_H

#include <QDebug>

#include <cmath>

class CMap;

class CObject
{
public:
    CObject();
    virtual void update() = 0;

    void setPosition(double _x, double _y);     //ustawia pozycje - Fx i Fy
    void setRotation(double _r);                //ustawia rotacje

    double getX();
    double getY();

    void setMap(CMap* _m);
    CMap* getMap();

    virtual void destroy();                   //robi toBeDestroyed na true, posszczególne obiekty dodają swoje efekty gdy się je niszczy
    bool shouldBeDestroyed();                 //zwraca toBeDestroyed

protected:
    CMap* FMap;                               //wskaznik na mape

private:
    double Fx;
    double Fy;
    double FRotation;

    bool toBeDestroyed = false;         //czy przy kolejnej iteracji petli objekt ma być zniszczony
};

#endif // COBJECT_H
