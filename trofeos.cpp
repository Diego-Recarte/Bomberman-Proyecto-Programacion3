#include "trofeos.h"

QPixmap Trofeos::imagen(int numero, int tamano){
    static const QPixmap hoja(":/trofeos");
    if (numero < 1 || numero > 16 || hoja.isNull()) {
        return QPixmap();
    }

    int ancho = hoja.width() / 4;
    int alto = hoja.height() / 4;
    int indice = numero - 1;

    QPixmap recorte = hoja.copy((indice % 4) * ancho, (indice / 4) * alto, ancho, alto);
    return recorte.scaled(tamano, tamano, Qt::KeepAspectRatio, Qt::SmoothTransformation);
}

QString Trofeos::nombre(int numero){
    static const char* const nombres[16] = {"Estrella", "Moneda", "Copa de plata", "Copa de bronce","Diamante azul", "Rubí", "Medalla de oro", "Medalla de plata","Medalla de bronce", "Corona", "Bolsa del tesoro", "Emblema de laurel","Emblema del rayo", "Reloj de arena", "Anillo con cetro", "Copa dorada"};
    if (numero < 1 || numero > 16) {
        return QString();
    }
    return QString::fromUtf8(nombres[numero - 1]);
}