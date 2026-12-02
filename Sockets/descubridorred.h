#ifndef DESCUBRIDORRED_H
#define DESCUBRIDORRED_H

#include <QObject>
#include <QUdpSocket>

class QTimer;

class DescubridorRed : public QObject
{
    Q_OBJECT

public:
    explicit DescubridorRed(QObject* parent = nullptr);
    void iniciar(bool servidor);
    void buscar();

signals:
    void servidorEncontrado(const QString& host);
    void servidorNoEncontrado();

private slots:
    void recibirDatagramas();
    void enviarBusqueda();

private:
    QUdpSocket socket;
    QTimer* temporizador = nullptr;
    QTimer* temporizadorInicial = nullptr;
    bool esServidor = false;
};

#endif // DESCUBRIDORRED_H
