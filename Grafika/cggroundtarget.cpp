#include "cggroundtarget.h"

CGGroundTarget::CGGroundTarget(CGroundTarget* _t)
{
    Target = _t;
    Type = Target->getType();

    switch(Type)
    {
    case Car:
        sprite.load(":/new/images/car.png");
        break;

    case AntiAir:
        sprite.load(":/new/images/antiair.png");
        break;

    case Truck:
        sprite.load(":/new/images/truck.png");
        break;

    case Tank:
        sprite.load(":/new/images/tank.png");
        break;

    case Bunker:
        sprite.load(":/new/images/bunker.png");
        break;

    case EnemyAircraft:
        sprite.load(":/new/images/enemy_plane.png");
        break;
    }
}

void CGGroundTarget::draw()
{
    //setRotation(Target->getAngle());
    setPos(Target->getX(), Target->getY());

    QGraphicsItem::update();
}

QRectF CGGroundTarget::boundingRect() const
{
    //if(Type == AntiAir)
      //  return QRectF(-100, -100, 200, 200);
    switch(Type)
    {
    case Car:
        return QRectF(-40, -15, 80, 30);

    case Truck:
        return QRectF(-36, -18, 72, 36);

    case Tank:
        return QRectF(-45, -15, 90, 30);

    case AntiAir:
        return QRectF(-40, -20, 80, 40);

    case Bunker:
        return QRectF(-40, 20, 80, 40);

    case EnemyAircraft:
        return QRectF(-60, -30, 120, 60);
    }

    //return QRectF(-40, -20, 80, 40);
}

QPainterPath CGGroundTarget::shape() const
{
    QPainterPath path;                          //tutaj trzeba dodać switcha i w zależności od typu ustawić tego addRecta, to wtedy nie bedzie rozciągniete
    switch(Type)
    {
    case Car:
    {
        path.addRect(-40, -15, 80, 30);
    }

    case Truck:
    {
        path.addRect(-36, -18, 72, 36);
    }

    case Tank:
    {
        path.addRect(-45, -15, 90, 30);
    }

    case AntiAir:
    {
        path.addRect(-40, -20, 80, 40);
    }

    case Bunker:
    {
        path.addRect(-40, -20, 80, 40);
    }

    case EnemyAircraft:
    {
        path.addRect(-60, -30, 120, 60);
    }
    }

    //if(Type==AntiAir)
      //  path.addRect(-100, -100, 200, 200);
    //else
        path.addRect(-40, -20, 80, 40);
    return path;
}

void CGGroundTarget::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *)
{
    //painter->setBrush(QColor(128, 128, 200, 128));      //rysuje prostokąt w którym mieści sie obrazek
    //painter->drawRect(-40, -20, 80, 40);
    //painter->setBrush(QColor(255, 2, 2, 128));        //kolor hitboxa, czyli gdzie trzeba trafic bombą zeby go zniszczyc


    switch(Type)
    {
    case Car:
    {
        painter->save();

        if(Target->getdX() > 0)
            painter->scale(-1, 1);

        painter->drawPixmap(-40, -15, 80, 30, sprite);
        painter->restore();

        //painter->drawEllipse(-22, -22, 44, 44);               //"hitbox"
        break;
    }

    case AntiAir:
        painter->save();

        if(Target->getdX() > 0)
            painter->scale(-1, 1);

        painter->drawPixmap(-40, -20, 80, 40, sprite);
        painter->restore();

        //painter->drawEllipse(-25, -25, 50, 50);               //"hitbox"

        //painter->setBrush(QColor(180, 180, 180, 128));      //rysuje zasieg rażenia
        //painter->drawEllipse(QPoint(0, 0), 200, 200);
        break;

    case Truck:
        painter->save();

        if(Target->getdX() > 0)
            painter->scale(-1, 1);

        painter->drawPixmap(-36, -18, 72, 36, sprite);
        painter->restore();

        //painter->drawEllipse(-12, -12, 24, 24);               //"hitbox"
        break;

    case Tank:
        painter->save();

        if(Target->getdX() > 0)
            painter->scale(-1, 1);

        painter->drawPixmap(-45, -15, 90, 30, sprite);
        painter->restore();

        //painter->drawEllipse(-11, -11, 22, 22);               //"hitbox"
        break;

    case Bunker:
        painter->save();

        if(Target->getdX() > 0)
            painter->scale(-1, 1);

        painter->drawPixmap(-40, -20, 80, 40, sprite);
        painter->restore();

        //painter->drawEllipse(-8, -8, 16, 16);               //"hitbox"

    case EnemyAircraft:
        painter->save();

        if(Target->getdX() > 0)
            painter->scale(-1, 1);

        painter->drawPixmap(-60, -30, 120, 60, sprite);
        painter->restore();
        break;
    }
}