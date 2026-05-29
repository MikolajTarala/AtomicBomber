#include "cmap.h"

CMap::CMap(QObject *parent): QObject{parent}        //nie wiem co to, dziwne
{
    FScene.setSceneRect(-600, -337, 1200, 675);
    FScene.setItemIndexMethod(QGraphicsScene::NoIndex);

    QPixmap bg(":/new/images/new_background.png");

    background = new QGraphicsPixmapItem(bg.scaled(1200, 675));
    background->setPos(-600, -337);         //dopasowane do tego konkretnego rozmiaru okna

    background->setZValue(-1000);

    FScene.addItem(background);

    qDebug() << bg.isNull();

    //FScene.setSceneRect(-300, -300, 600, 600);
    //FScene.setItemIndexMethod(QGraphicsScene::NoIndex);
}

void CMap::step()
{
    for(int i = 0; i < (int)AllCObjs.size();)
        if(AllCObjs[i]->shouldBeDestroyed())
            deleteObject(i);
        else
        {
            AllCObjs[i]->update();
            AllCGobjs[i]->draw();
            i++;
        }

    for(int i = 0; i < (int)AllTargets.size();)      //po trafieniu bombą usuwa cele i dodaje punkty
        if(AllTargets[i]->shouldBeDestroyed())
        {
            if(AllTargets[i]->getType() != EnemyAircraft)       //jeśli cokolwiek innego niz wrogi samolot
            {
                FScene.removeItem(textPunkty);          //zmienia punkty
                points++;
                updatePunkty();
            }

            AllTargets.erase(AllTargets.begin() + i);
        }
        else
        {
            if(AllTargets[i]->getType() == AntiAir || AllTargets[i]->getType() == EnemyAircraft)                                                                         //jesli AntiAir albo EnemyAircraft to ma sprawdzic czy gracz jest w zasiegu i zaczzac strzelac
                if(distance(AllTargets[i]->getX(), AllTargets[i]->getY(), Player->getX(), Player->getY()) < 100000)
                {
                    if(AllTargets[i]->getTimeSinceLastShot() > 150)
                    {
                        AllTargets[i]->restartTimeSinceLastShot();
                        newBullet(AllTargets[i]->getX(), AllTargets[i]->getY());
                    }
                }

            i++;
        }

    if(AllTargets.empty() && startNewWave)
    {
        startNewWave = false;
        newWave();
    }

    spawnEnemyAircraft();
}

void CMap::bombExplosion(double bX, double bY)                           //x i y bomby
{
    qDebug() << "Bomb explosion";
    for(CGroundTarget* iTarget : AllTargets)                            //przelatuje przez wszystkie cele naziemne
    {
        double d = distance(bX, bY, iTarget->getX(), iTarget->getY());  //liczy dystans od bomby do celu, wartość to kwadraty odległości - jak jest odpowiednio bisko to go niszczy, różne typy mają różne dystance
        //zrobic zeby d zmniejszało sie gdy blastPower rosnie

        if(d < iTarget->getMyDistance(iTarget->getType()) || UNLIMITED_BLAST)             //bierze dystans dla danego typu, jak jest w zasięgu to niszczy
            iTarget->destroy();
    }
}

void CMap::newBullet(double x, double y)
{
    CBullet* Bullet = new CBullet(Player, x, y, speed);
    Bullet->setMap(this);
    CGBullet* GBullet = new CGBullet(Bullet);
    addObject(Bullet, GBullet);
}

void CMap::deleteObject(int i)
{
    if(i < 0 || i >= (int)AllCGobjs.size())
        return;

    if(dynamic_cast<CBomb*>(AllCObjs[i]))               //jesli usuwa bombe
    {
        numberOfBombs--;
        bombExplosion(AllCObjs[i]->getX(), AllCObjs[i]->getY());
    }
    else if(dynamic_cast<CPlayer*>(AllCObjs[i]))        //jesli usuwa gracza
    {
        FScene.removeItem(textZycia);
        lifesLeft--;                                    //zmniejsza ilosc zyc
        updateZycia();

        if(lifesLeft != 0 || UNLIMITED_LIFES)           //jeśli jeszcze ma
            createPlayer();
        else                                            //jesli nie ma juz życ
            gameOver();
    }

    FScene.removeItem(AllCGobjs[i]);

    AllCGobjs.erase(AllCGobjs.begin() + i);
    AllCObjs.erase(AllCObjs.begin() + i);

    qDebug() << "Object Removed";
}

void CMap::spawnEnemy(TypeOfTarget type)
{
    CGroundTarget* NewTarget = new CGroundTarget(type, speed);          //tworzy cel naziemny - potem trzeba to zautomatyzować, od 0 do 5 bo tyle jest typów
    NewTarget->setMap(this);
    CGGroundTarget* GNewTarget = new CGGroundTarget(NewTarget);

    addObject(NewTarget, GNewTarget);
    addTarget(NewTarget);
}

void CMap::newWave()
{
    spawnEnemy(Bunker);
    for(int i = 0; i < 5; i++)
    {
        spawnEnemy((TypeOfTarget)QRandomGenerator::global()->bounded(0, 4));
    }
    waveNumber++;

    FScene.removeItem(textFala);
    updateFala();

    startNewWave = true;
}

void CMap::addObject(CObject* _obj, CGObject* _gobj)
{
    AllCObjs.push_back(_obj);
    AllCGobjs.push_back(_gobj);

    _gobj->setPos(_obj->getX(), _obj->getY());
    FScene.addItem(_gobj);
}

void CMap::dropBomb()
{
    if(Player == nullptr)
    {
        qDebug() << "ERROR - PLAYER NOT FOUND - NO BOMB WAS DROPPED";
        return;
    }
    if(numberOfBombs < maxNumberOfBombs || UNLIMITED_BOMBS)     //jak bomb jest już tyle co maxNumberOfBombs to nie zrzuca
    {
        numberOfBombs++;

        CBomb* Bomba = new CBomb(Player->getX(), Player->getY(), Player->getdX(), Player->getdY(), speed);
        Bomba->setMap(this);
        CGBomb* GBomba = new CGBomb(Bomba);

        addObject(Bomba, GBomba);
    }
}

void CMap::createPlayer()
{
    //zrobic tak zeby nie respawnowal sie od razu i dodac immunity frames
    maxNumberOfBombs = 3;

    Player = new CPlayer(speed);
    Player->setPosition(-629, -200);
    Player->setMap(this);

    CGPlayer* GPlayer = new CGPlayer(Player);

    addObject(Player, GPlayer);
}

void CMap::spawnEnemyAircraft()
{
    if(timeSinceLastEnemyAircraftSpawn.elapsed() > 17000)           //17 sekund przed ypisujee alert, ktory ostrzega gracza
    {
        if(FScene.items().contains(textWarning))
            FScene.removeItem(textWarning);
        warning();
    }

    if(timeSinceLastEnemyAircraftSpawn.elapsed() > 20000)
    {
        FScene.removeItem(textWarning);
        timeSinceLastEnemyAircraftSpawn.restart();
        spawnEnemy(EnemyAircraft);
    }
}

void CMap::warning()
{
    textWarning = FScene.addText("ENEMY AIRCRAFT DETECTED!");
    textWarning->setFont(QFont("Arial Black", 10));
    textWarning->setDefaultTextColor(QColor(255, 255, 255));
    textWarning->setPos(350 + QRandomGenerator::global()->bounded(-5, 5), -200 + QRandomGenerator::global()->bounded(-5, 5));
}

void CMap::updatePunkty()
{
    qDebug() << "Ponits: " << points;

    textPunkty = FScene.addText("Punkty: " + QString::number(points));
    textPunkty->setFont(QFont("Arial Black", 15));          //potem mozna zastąpić czymś lepszym, bo to wogóle nie działa, nie usuwa wcześniejszego tekstu, wszystko sie na siebie nakłada
    textPunkty->setDefaultTextColor(QColor(255, 255, 255));
    textPunkty->setPos(-250, -300);
}

void CMap::updateZycia()
{
    qDebug() << "RESPAWNED - Lifes left: " << lifesLeft;

    textZycia = FScene.addText("Zycia: " + QString::number(lifesLeft));
    textZycia->setFont(QFont("Arial Black", 15));
    textZycia->setDefaultTextColor(QColor(255, 255, 255));
    textZycia->setPos(-550, -300);
}

void CMap::updateFala()
{
    qDebug() << "Fala " << waveNumber;

    textFala = FScene.addText("Fala: " + QString::number(waveNumber));
    textFala->setFont(QFont("Arial Black", 15));
    textFala->setDefaultTextColor(QColor(255, 255, 255));
    textFala->setPos(-400, -300);
}

void CMap::gameOver()
{
    qDebug() << "GAME OVER\nPoints: " << points;

    FTimer->stop();

    QGraphicsTextItem* endScreen = FScene.addText("GAME OVER");         //można zastąpić obrazkiem

    endScreen->setDefaultTextColor(Qt::white);
    endScreen->setFont(QFont("Arial Black", 40));
    endScreen->setPos(-200, -200);

    QGraphicsTextItem* endPoints = FScene.addText("PUNKTY: " + QString::number(points));

    endPoints->setDefaultTextColor(QColor(255, 255, 255));
    endPoints->setFont(QFont("Arial Black", 20));
    endPoints->setPos(-100, -100);

    QGraphicsTextItem* endText = FScene.addText("Continue\n  [enter]");
    endText->setDefaultTextColor(Qt::white);
    endText->setFont(QFont("Arial Black", 20));
    endText->setPos(-80, 0);

    //dodac leaderboard
}

double CMap::distance(double x1, double y1, double x2, double y2)       //zwraca kwadrat odległości
{
    return (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2);
}

void CMap::increaseMaxNumberOfBombs()
{
    maxNumberOfBombs++;
}

void CMap::changeNumberOfBombs(int i)
{
    numberOfBombs += i;
}

void CMap::startTimeSinceLastEnemyAircraftSpawn()
{
    timeSinceLastEnemyAircraftSpawn.start();
}

void CMap::addTarget(CGroundTarget* _gT)
{
    AllTargets.push_back(_gT);
}

void CMap::increaseLifesLeft(int _l)
{
    lifesLeft += _l;
}

//niżej są już tylko getery i setery

int CMap::getWaveNumber()
{
    return waveNumber;
}

QGraphicsScene* CMap::getScene()
{
    return &FScene;
}

int CMap::getNumberOfBombs()
{
    return numberOfBombs;
}

int CMap::getMaxNumberOfBombs()
{
    return maxNumberOfBombs;
}

int CMap::getLifesLeft()
{
    return lifesLeft;
}

double CMap::getSpeed()
{
    return speed;
}

CPlayer* CMap::getPlayer()
{
    return Player;
}

void CMap::setTimer(QTimer* _timer)
{
    FTimer = _timer;
}