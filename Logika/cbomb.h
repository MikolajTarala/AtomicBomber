#ifndef CBOMB_H
#define CBOMB_H

#include <cmath>

#include "cobject.h"

class CBomb : public CObject
{
public:
    CBomb(double _x, double _y, double _dx, double _dy, double _s = 5);

    void setAngle();
    void update() override;

    double getAngle();

private:
    double g;       //grawitacja, przyspieszenie grawitacyjne
    double speed;
    double dX;
    double dY;
    double angle;
};

#endif // CBOMB_H
