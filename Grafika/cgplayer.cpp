#include "cgplayer.h"

CGPlayer::CGPlayer(CPlayer* _p)
{
    Player = _p;
    sprite.load(":/new/images/new_plane.png");
}

void CGPlayer::draw()
{
    setRotation(Player->getAngle());            //bierze sobie pozycje i rotacje od logicznej części Playera
    setPos(Player->getX(), Player->getY());

    QGraphicsItem::update();
}

QRectF CGPlayer::boundingRect() const
{
    return QRectF(-38, -14, 76, 28);        //te wszystkie koordynaty działają tak, że względem (0,0) wyznaczasz jeden skrajny punkt (dwie pierwsze liczby) i drugi (dwie kolejne)
}

QPainterPath CGPlayer::shape() const
{
    QPainterPath path;
    path.addRect(-38, -14, 76, 28);
    return path;
}

void CGPlayer::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *)
{
    double angle = Player->getAngle();
    painter->save();

    if(angle > 90 && angle < 270)
    {
        painter->scale(1, -1);
    }
    painter->drawPixmap(-38, -14, 76, 28, sprite);
    painter->restore();

    /*
    painter->setBrush(QColor(170, 170, 170));
    painter->drawRect(7, -4, 15, 8);

    painter->setBrush(QColor(39, 176, 245));
    painter->drawEllipse(-10, -10, 20, 20);
    */
}