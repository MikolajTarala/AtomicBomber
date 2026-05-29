#ifndef CGGROUNDTARGET_H
#define CGGROUNDTARGET_H

#include "cgobject.h"
#include "../Logika/cgroundtarget.h"

class CGGroundTarget : public CGObject
{
public:
    CGGroundTarget(CGroundTarget* _t);

    void draw() override;

    QRectF boundingRect() const override;
    QPainterPath shape() const override;

    void paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *) override;

private:
    CGroundTarget* Target;
    TypeOfTarget Type;
    QPixmap sprite;
};

#endif // CGGROUNDTARGET_H
