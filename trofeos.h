#ifndef TROFEOS_H
#define TROFEOS_H

#include <QPixmap>
#include <QString>

class Trofeos {
public:
    static QPixmap imagen(int numero, int tamano);
    static QString nombre(int numero);
};

#endif// TROFEOS_H
