#include "Logika/cgame.h"

#include <QApplication>
#include <QPushButton>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    CGame game;

    //game.openMenu();
    game.startGame();

    return a.exec();
}
