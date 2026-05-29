#include "cgbomb.h"

#include <QDebug>

CGBomb::CGBomb(CBomb* _b)
{
    Bomba = _b;
    sprite.load(":/new/images/new_bomb.png");
}

void CGBomb::draw()
{
    setRotation(Bomba->getAngle() / 3.14 * 180 - 90);       //przerabia radiany na kąty
    setPos(Bomba->getX(), Bomba->getY());

    QGraphicsItem::update();
}

QRectF CGBomb::boundingRect() const
{
    return QRectF(-4, -8, 8, 16);        //te wszystkie koordynaty działają tak, że względem (0,0) wyznaczasz jeden skrajny punkt (dwie pierwsze liczby) i drugi (dwie kolejne)
}

QPainterPath CGBomb::shape() const
{
    QPainterPath path;
    path.addRect(-4, -8, 8, 16);
    return path;
}

void CGBomb::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *)
{
    painter->drawPixmap(-4, -8, 8, 16, sprite);
}