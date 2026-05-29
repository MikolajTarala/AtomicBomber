#ifndef CGPLAYER_H
#define CGPLAYER_H

#include "cgobject.h"
#include "../Logika/cplayer.h"

//pousuwałem include QPixmap i QPainter, przeniosłem je do CGObject - cała grafika i tak ma go zaincludowanego

class CGPlayer : public CGObject
{
public:
    CGPlayer(CPlayer* _p);
    void draw() override;

    QRectF boundingRect() const override;
    QPainterPath shape() const override;

    void paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *) override;

private:
    CPlayer* Player;
    QPixmap sprite;
};

#endif // CGPLAYER_H
