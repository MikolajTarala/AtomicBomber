#ifndef CMAP_H
#define CMAP_H

#include <QGraphicsScene>
#include <QObject>
#include <QTimer>
#include <QString>
#include <QElapsedTimer>
#include <QGraphicsPixmapItem>

#include <deque>

#include "cobject.h"
#include "../Grafika/cgobject.h"
#include "cbomb.h"
#include "../Grafika/cgbomb.h"
#include "cplayer.h"
#include "../Grafika/cgplayer.h"
#include "cgroundtarget.h"
#include "../Grafika/cggroundtarget.h"
#include "cbullet.h"
#include "../Grafika/cgbullet.h"

class CMap: public QObject
{
    Q_OBJECT
public:
    explicit CMap(QObject *parent = nullptr);

    void addObject(CObject* _obj, CGObject* _gobj);                     //dodaje nowy obiekt
    void deleteObject(int i);

    void dropBomb();
    void bombExplosion(double bX, double bY);

    void createPlayer();
    void newWave();
    void gameOver();

    void newBullet(double x, double y);
    void spawnEnemyAircraft();
    void spawnEnemy(TypeOfTarget type);

    //tekst
    void updatePunkty();
    void updateZycia();
    void updateFala();
    void warning();             //ostrzega przed wrogim samolotem

    //krótkie funkcje
    double distance(double x1, double y1, double x2, double y2);        //zwraca kwadrat odległości
    void addTarget(CGroundTarget* _gT);                                 //dodaje nowy cel do listy celów
    void increaseLifesLeft(int _l = 1);
    void increaseMaxNumberOfBombs();
    void changeNumberOfBombs(int i = -1);

    //timery
    void startTimeSinceLastEnemyAircraftSpawn();

    //getery
    CPlayer* getPlayer();
    QGraphicsScene* getScene();
    double getSpeed();
    int getNumberOfBombs();
    int getMaxNumberOfBombs();
    int getWaveNumber();
    int getLifesLeft();

    //setery
    void setTimer(QTimer* _timer);

private:
    QGraphicsScene FScene;
    QTimer* FTimer;
    CPlayer* Player;                                //gracz
    QGraphicsPixmapItem* background;

    int numberOfBombs = 0;
    int maxNumberOfBombs;
    double speed = 3;
    int blastPower = 1;

    int points = 0;
    int waveNumber = 0;
    int lifesLeft = 3;
    bool startNewWave = true;

    //timery
    QElapsedTimer timeSinceLastEnemyAircraftSpawn;

    //tekst
    QGraphicsTextItem* textZycia;
    QGraphicsTextItem* textPunkty;
    QGraphicsTextItem* textFala;
    QGraphicsTextItem* textWarning;

    //listy obiektów
    std::deque<CObject*> AllCObjs;                  //lista wszystkich obiektów logicznych
    std::deque<CGObject*> AllCGobjs;                //lista wszystkich graficznych

    std::deque<CGroundTarget*> AllTargets;

    //czity
    bool UNLIMITED_BOMBS = false;
    bool UNLIMITED_LIFES = false;
    bool UNLIMITED_BLAST = false;

public slots:
    void step();
};

#endif // CMAP_H
