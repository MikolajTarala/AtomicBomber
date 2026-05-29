#ifndef CGAME_H
#define CGAME_H

#include <QGraphicsView>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QTimer>
#include <QPushButton>

#include "cmap.h"

class CGame : public QGraphicsView
{
    Q_OBJECT

public:
    explicit CGame(QWidget *parent = nullptr);

    void openMenu();
    void startGame();
    void stopGame();

    CMap* getMap();

    void increaseMaxNumberOfBombs();

protected:
    void mousePressEvent(QMouseEvent* event);
    void mouseMoveEvent(QMouseEvent* event);
    void keyPressEvent(QKeyEvent* event);

private:
    CMap* FMap;
    QTimer* FTimer;
    QGraphicsView* FView;
};

#endif // CGAME_H
