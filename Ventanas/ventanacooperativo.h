#ifndef VENTANACOOPERATIVO_H
#define VENTANACOOPERATIVO_H

#include <QWidget>
#include <QJsonObject>

class QTableWidget;
class QLabel;
class QPushButton;
class QLineEdit;
class QSpinBox;
class QCheckBox;

class VentanaCooperativo : public QWidget {
    Q_OBJECT
public:
    explicit VentanaCooperativo(QWidget* padre = nullptr);
    void establecerUsuario(const QString& usuario);
    void actualizarListaSalas(const QString& json);
    void procesarEventoSala(const QString& json);

signals:
    void listarSalasSolicitado();
    void crearSalaSolicitado(const QString& nombre, int maxJugadores, bool inicioAutomatico);
    void unirseSalaSolicitado(const QString& idSala);
    void salirSalaSolicitado();
    void iniciarSalaSolicitado();
    void volverSolicitado();
    void partidaSolicitada(const QJsonObject& sala);

private slots:
    void crearSala();
    void unirseSala();
    void salirSala();
    void iniciarSala();

private:
    QString usuarioActual;
    QString idSalaActual;
    bool soyAdmin = false;
    QTableWidget* tablaSalas = nullptr;
    QLabel* etiquetaEstado = nullptr;
    QLabel* etiquetaSala = nullptr;
    QPushButton* botonUnirse = nullptr;
    QPushButton* botonSalir = nullptr;
    QPushButton* botonIniciar = nullptr;
    QLineEdit* nombreSala = nullptr;
    QSpinBox* maxJugadores = nullptr;
    QCheckBox* inicioAutomatico = nullptr;
    void mostrarEstadoSala(const QJsonObject& sala);
};

#endif
