#ifndef CGBULLET_H
#define CGBULLET_H

#include "cgobject.h"
#include "../Logika/cbullet.h"

class CGBullet : public CGObject
{
public:
    CGBullet(CBullet* _b);

    void draw() override;

    QRectF boundingRect() const override;
    QPainterPath shape() const override;

    void paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *) override;

private:
    CBullet* Bullet;
    QPixmap sprite;
};

#endif // CGBULLET_H
