#ifndef CGOBJECT_H
#define CGOBJECT_H

#include <QGraphicsItem>
#include <QPainter>
#include <QPointF>
#include <QPixmap>

class CGObject : public QGraphicsItem
{
public:
    CGObject();
    virtual void draw() = 0;

    QRectF boundingRect() const override = 0;
    QPainterPath shape() const override = 0;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override = 0;
};

#endif // CGOBJECT_H
