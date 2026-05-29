#include "cgame.h"

CGame::CGame(QWidget *parent) : QGraphicsView(parent), FMap(new CMap(this)), FTimer(new QTimer(this))
{
    connect(FTimer, &QTimer::timeout, FMap, &CMap::step);

    setScene(FMap->getScene());

    setRenderHint(QPainter::Antialiasing);
    setCacheMode(QGraphicsView::CacheBackground);
    setViewportUpdateMode(QGraphicsView::BoundingRectViewportUpdate);
    setDragMode(QGraphicsView::ScrollHandDrag);
    setWindowTitle("Atomic Bomber");
    setFixedSize(1200, 675);                    //rozmiar okna, nie da sie go rozciągnąć/zwężyć w trakcie gry

    show();
}

void CGame::openMenu()
{
    /*
    QPushButton startButton("START");
    startButton.resize(200, 60);
    startButton.move(0, 0);
    startButton.show();

    auto placeholder = QObject::connect(&startButton, &QPushButton::clicked,
                                        [this]() { startGame(); });
*/
}

void CGame::startGame()
{
    FTimer->start(16);
    FMap->createPlayer();
    FMap->setTimer(FTimer);
    FMap->updatePunkty();
    FMap->updateZycia();
    FMap->updateFala();
    FMap->startTimeSinceLastEnemyAircraftSpawn();
}

void CGame::stopGame(){
    FTimer->stop();
}

CMap* CGame::getMap()
{
    return FMap;
}

void CGame::mousePressEvent(QMouseEvent* event)         //co sie dzieje jak się wciśnie jakiś klawisz myszy
{
    if(event->button() == Qt::LeftButton)               //jak lewy to daje playerowi cel w postaci punktu - QPointF, czyli punkt z liczbami po przecinku
        (FMap->getPlayer())->setTarget(mapToScene(event->pos()));
    if(event->button() == Qt::RightButton)              //jak prawy to zrzuca bombe
        FMap->dropBomb();
}

void CGame::mouseMoveEvent(QMouseEvent* event)          //jak się ruszy myszką
{
    if(event->buttons() == Qt::LeftButton)                  //i jak jest trzymany lewy
        (FMap->getPlayer())->setTarget(mapToScene(event->pos()));        //to też nadaje cel
}

void CGame::keyPressEvent(QKeyEvent* event)
{
    if(event->key() == Qt::Key_Enter)
    {
        startGame();
    }
}