#ifndef CGBOMB_H
#define CGBOMB_H

#include "cgobject.h"
#include "../Logika/cbomb.h"

class CGBomb : public CGObject
{
public:
    CGBomb(CBomb* _b);
    void draw() override;

    QRectF boundingRect() const override;
    QPainterPath shape() const override;

    void paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *) override;

private:
    CBomb* Bomba;
    QPixmap sprite;
};

#endif // CGBOMB_H
