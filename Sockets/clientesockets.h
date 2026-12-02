#ifndef CLIENTESOCKETS_H
#define CLIENTESOCKETS_H

#include <QObject>
#include <QString>

class QThread;
class GestorSockets;

class ClienteSockets : public QObject
{
    Q_OBJECT

public:
    explicit ClienteSockets(QObject* parent = nullptr);
    ~ClienteSockets() override;

    void iniciar();
    void solicitarInicioSesion(const QString& nombre);
    void cerrarSesion();
    void eliminarCuentaActiva();
    void actualizarRanking(const QString& rankingJson);
    void solicitarRanking();
    void publicarEventoCooperativo(const QString& eventoJson);
    void listarSalas();
    void crearSala(const QString& nombre, int maxJugadores, bool inicioAutomatico);
    void unirseASala(const QString& idSala);
    void salirDeSala();
    void iniciarSala();

signals:
    void inicioSolicitado(const QString& host, quint16 puerto);
    void loginSolicitado(const QString& nombre);
    void logoutSolicitado();
    void eliminarCuentaSolicitada();
    void rankingPublicado(const QString& rankingJson);
    void rankingSolicitado();
    void comandoSalaSolicitado(const QString& comandoJson);
    void eventoCooperativoSolicitado(const QString& eventoJson);

    void conexionCambiada(bool conectado, const QString& detalle);
    void inicioSesionRespondido(bool aceptado, const QString& mensaje);
    void rankingRecibido(const QString& rankingJson);
    void eventoSalaRecibido(const QString& eventoJson);
    void eventoCooperativoRecibido(const QString& envelopeJson);

private:
    QThread* hilo = nullptr;
    GestorSockets* trabajador = nullptr;
    QString host;
    quint16 puerto = 45454;
    bool iniciado = false;
};

#endif // CLIENTESOCKETS_H
