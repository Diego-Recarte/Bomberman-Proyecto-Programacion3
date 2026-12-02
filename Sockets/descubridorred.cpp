#include "descubridorred.h"

#include <QHostAddress>
#include <QTimer>

namespace {
constexpr quint16 PUERTO_DESCUBRIMIENTO = 45455;
const QByteArray MENSAJE_BUSQUEDA = "BOMBERMAN_DISCOVER_V1";
const QByteArray MENSAJE_SERVIDOR = "BOMBERMAN_SERVER_V1";
}

DescubridorRed::DescubridorRed(QObject* parent) : QObject(parent)
{
    temporizador = new QTimer(this);
    temporizador->setInterval(1000);
    temporizadorInicial = new QTimer(this);
    temporizadorInicial->setSingleShot(true);
    temporizadorInicial->setInterval(2000);
    connect(&socket, &QUdpSocket::readyRead, this, &DescubridorRed::recibirDatagramas);
    connect(temporizador, &QTimer::timeout, this, &DescubridorRed::enviarBusqueda);
    connect(temporizadorInicial, &QTimer::timeout, this, &DescubridorRed::servidorNoEncontrado);
}

void DescubridorRed::iniciar(bool servidor)
{
    esServidor = servidor;
    temporizador->stop();
    temporizadorInicial->stop();
    socket.close();
    const quint16 puerto = esServidor ? PUERTO_DESCUBRIMIENTO : 0;
    socket.bind(QHostAddress::AnyIPv4, puerto);
    if (!esServidor) {
        buscar();
    }
}

void DescubridorRed::buscar()
{
    if (esServidor) {
        return;
    }
    enviarBusqueda();
    temporizador->start();
    temporizadorInicial->start();
}

void DescubridorRed::enviarBusqueda()
{
    if (esServidor || socket.state() != QAbstractSocket::BoundState) {
        return;
    }
    socket.writeDatagram(MENSAJE_BUSQUEDA, QHostAddress::Broadcast, PUERTO_DESCUBRIMIENTO);
    socket.writeDatagram(MENSAJE_BUSQUEDA, QHostAddress::LocalHost, PUERTO_DESCUBRIMIENTO);
}

void DescubridorRed::recibirDatagramas()
{
    while (socket.hasPendingDatagrams()) {
        QByteArray mensaje;
        mensaje.resize(static_cast<qsizetype>(socket.pendingDatagramSize()));
        QHostAddress remitente;
        quint16 puertoRemitente = 0;
        socket.readDatagram(mensaje.data(), mensaje.size(), &remitente, &puertoRemitente);

        if (esServidor && mensaje == MENSAJE_BUSQUEDA) {
            socket.writeDatagram(MENSAJE_SERVIDOR, remitente, puertoRemitente);
        } else if (!esServidor && mensaje == MENSAJE_SERVIDOR) {
            temporizador->stop();
            temporizadorInicial->stop();
            emit servidorEncontrado(remitente.toString());
        }
    }
}
