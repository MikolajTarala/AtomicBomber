#include "cplayer.h"

CPlayer::CPlayer(double _s, double _tS)
{
    speed = _s;
    turnSpeed = _tS;
    angle = 0;
    targetAngle = 0;
    isTarget = false;
}

void CPlayer::update()
{
    //qDebug() << "Update Player";

    setAngle();

    setMovement();
    setPosition(getX() + dX * speed, getY() + dY * speed);

    if(collision())
    {
        qDebug() << "Player collided with ground";
        destroy();
    }
}

void CPlayer::setTarget(QPointF p)          //ustawia punkt p jako cel
{
    isTarget = true;
    target = p;
}

double CPlayer::relativeAngle(double a, double b)
{
    return std::min(std::abs(a - b), std::abs(std::abs(a - b) - 3600));  //zwraca kąt wypukły pomiędzy półprostymi wychodzącymi z x i y punktu, nachylonymi do osi OX o a i b stopni
}

double CPlayer::getAngle()               //zwraca kąt w postaci double z 1 cyfrą po przecinku
{
    return angle/10.0;
}

void CPlayer::setMovement()
{
    if(angle == targetAngle)        //żeby sie nie psuło, że ktoś skręca przy granicy mapy i przenosi go na chwile na drugą strone
    {
        if(getX() > 630)
        {
            setPosition(-630, getY());            //jeśli wyleci poza ekran to przenosi go na drugą strone
            qDebug() << "Teleported R -> L";
        }
        else if(getX() < -630)
        {
            setPosition(630, getY());
            qDebug() << "Teleported L -> R";
        }
    }

    if(getY() < -370 && dY < 0)                       //jak udeży w sufit to ma sie obrócić
    {
        qDebug() << "Bump";
        dY = dY * (-1);
        angle = 3600 - angle;
        targetAngle = angle;    //jakby tego nei było, to po odbiciu targetAngle i angle nie byłyby równe i jak gracz wyleci za daleko na prawo albo lewo, to angle == targetAngle z wczesniejszego ifa nie bedzie spełnione
    }

    dX = std::cos(angle * 3.14 / 1800);      //mozna zamienic na M_PI albo jakis inny const
    dY = std::sin(angle * 3.14 / 1800);
}

void CPlayer::setAngle()
{
    if(!isTarget)                                       //jak nie ma celu to nie ma sensu szukac
        return;

    targetAngle = (int)(std::atan2(target.y() - getY(), target.x() - getX()) / 3.14 * 1800);      //jego kąt nachylenia

    if(targetAngle < 0)                                 //poprawia kąt - jakby nie bylo tego if'a to dla 1 i 2 ćW układy współrzędnych kąt byłby na minusie - wina arcusa tangensa
        targetAngle += 3600;

    if(targetAngle > 3600)                               //żeby angle i targetAngle nie przekroczyło 360 stopni - jak przekroczy to zaczyna od 0
        targetAngle -= 3600;
    else if (targetAngle < 0)
        targetAngle += 3600;

    if(angle > 3600)
        angle -= 3600;
    else if (angle < 0)
        angle += 3600;

    if(targetAngle != angle)                            //zgaduje ze istnieje jakieś bardziej eleganckie rozwiązanie inż ta ściana zagnieżdżonych ifów, no ale jest jak jest. takie życie.
    {
        if(std::abs(angle - targetAngle) <= turnSpeed + 10)          //jak różnica pomiędzy kątami jest mniejsza niz 5 to snap to targetAngle
            angle = targetAngle;
        else                                                        //w przeciwnym wypadku zobacz w którą strone sie obrócić i sie tam obróć o turnSpeed
        {
            double r = relativeAngle(angle, targetAngle);
            if(r == targetAngle - angle || r == targetAngle + 3600 - angle)
                angle += turnSpeed;
            else
                angle -= turnSpeed;
        }
    }

    if(targetAngle == angle)                                        //jak leci prosto na cel to znaczy ze w niego trafi, więc isTarget  = false
        isTarget = false;
}

double CPlayer::getdX()
{
    return dX;
}

double CPlayer::getdY()
{
    return dY;
}

bool CPlayer::collision()
{
    return getY() > 300;
}