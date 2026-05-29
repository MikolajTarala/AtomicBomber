#include "cgbullet.h"

CGBullet::CGBullet(CBullet* _b)
{
    Bullet = _b;
    sprite.load(":/new/images/bullet.png");
}

void CGBullet::draw()
{
    setRotation(Bullet->getAngle() + 270);       //przerabia radiany na kąty
    setPos(Bullet->getX(), Bullet->getY());

    QGraphicsItem::update();
}

QRectF CGBullet::boundingRect() const
{
    return QRectF(-8, -8, 16, 16);        //te wszystkie koordynaty działają tak, że względem (0,0) wyznaczasz jeden skrajny punkt (dwie pierwsze liczby) i drugi (dwie kolejne)
}

QPainterPath CGBullet::shape() const
{
    QPainterPath path;
    path.addRect(-8, -8, 16, 16);
    return path;
}

void CGBullet::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *)
{
    painter->drawPixmap(-8, -8, 16, 16, sprite);
}