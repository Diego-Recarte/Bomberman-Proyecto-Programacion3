#ifndef GESTORSOCKETS_H
#define GESTORSOCKETS_H

#include <QObject>
#include <QHash>
#include <QJsonArray>
#include <QJsonObject>
#include <QQueue>
#include <QTcpServer>
#include <QTcpSocket>

class DescubridorRed;

class GestorSockets : public QObject
{
    Q_OBJECT

public:
    explicit GestorSockets(QObject* parent = nullptr);

public slots:
    void iniciar(const QString& host, quint16 puerto);
    void solicitarInicioSesion(const QString& nombre);
    void cerrarSesion();
    void eliminarCuentaActiva();
    void actualizarRanking(const QString& rankingJson);
    void solicitarRanking();
    void procesarComandoSala(const QString& comandoJson);
    void procesarEventoCooperativo(const QString& eventoJson);

signals:
    void conexionCambiada(bool conectado, const QString& detalle);
    void inicioSesionRespondido(bool aceptado, const QString& mensaje);
    void rankingRecibido(const QString& rankingJson);
    void eventoSalaRecibido(const QString& eventoJson);
    void eventoCooperativoRecibido(const QString& envelopeJson);

private slots:
    void aceptarConexiones();
    void procesarDatosCliente();
    void procesarDatosServidor();
    void clienteDesconectado();
    void servidorDesconectado();

private:
    void conectarAlServidor();
    void programarReconexion();
    void enviarSolicitud(const QJsonObject& solicitud);
    void enviarPendientes();
    void responder(QTcpSocket* socket, const QJsonObject& respuesta);
    void procesarSolicitud(QTcpSocket* socket, const QJsonObject& solicitud);
    void enviarRanking(QTcpSocket* socket);
    void difundirRanking();
    void cargarRanking();
    void guardarRanking();
    QJsonArray rankingOrdenado() const;
    void liberarSesion(QTcpSocket* socket);
    void publicarSalas();
    void difundirSala(const QJsonObject& evento);
    void quitarDeSala(const QString& usuario, bool notificar = true);

    QTcpServer* servidor = nullptr;
    QTcpSocket* cliente = nullptr;
    DescubridorRed* descubridor = nullptr;
    QHash<QTcpSocket*, QByteArray> buffersServidor;
    QHash<QTcpSocket*, QString> sesionesPorSocket;
    QHash<QString, QTcpSocket*> socketsPorSesion;
    QHash<QString, QJsonObject> puntajes;
    QHash<QString, QJsonObject> salas;
    QHash<QString, QString> salaPorUsuario;
    QByteArray bufferCliente;
    QQueue<QJsonObject> solicitudesPendientes;
    QString hostServidor;
    QString nombreSesion;
    QString nombreSesionSolicitada;
    QString rutaRanking;
    quint16 puertoServidor = 45454;
    bool esServidor = false;
    bool autodescubrimiento = false;
    bool inicioSesionPendiente = false;
    bool conexionFallida = false;
    bool reconexionProgramada = false;
};

#endif // GESTORSOCKETS_H
