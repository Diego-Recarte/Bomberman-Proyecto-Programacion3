#ifndef VENTANAJUEGO_H
#define VENTANAJUEGO_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include <QKeyEvent>
#include "nivel.h"
#include <QTimer>


class QPushButton;
class QResizeEvent;
class ControladorJuego;
class QGraphicsTextItem;
class QGraphicsPixmapItem;
class PanelItems;
class PanelVida;
class Popout;
#include <QPixmap>

class VentanaJuego : public QGraphicsView
{

    Q_OBJECT
public:
    VentanaJuego(const NivelConfiguracion& config = Nivel::crear(1));
    ~VentanaJuego() override;

    void pausar();
    void reanudar();
    void detenerTodo();
    bool tesoroRecogido() const;



protected:
    void keyPressEvent(QKeyEvent* evento) override;
    void keyReleaseEvent(QKeyEvent* evento) override;
    void resizeEvent(QResizeEvent* evento) override;
    void drawBackground(QPainter* pintor, const QRectF& area) override;
signals:
    void ajustesSolicitados();
    void solicitudEfecto(const QString& nombre);
    void volverMenuSolicitado();
    void partidaFinalizada(bool victoria);



private slots:
    void actualizarTiempo();


private:

    PanelVida* panelVida = nullptr;

    PanelItems* panelItems = nullptr;
    QGraphicsScene* escena = nullptr;
    ControladorJuego* controlador = nullptr;
    QTimer* temporizadorMovimiento = nullptr;

    enum class EstadoPartida { EnCurso,
                               Derrota,
                               Victoria
    };
    EstadoPartida estadoPartida = EstadoPartida::EnCurso;


    QGraphicsTextItem* textoVida = nullptr;
    QGraphicsPixmapItem* corazonPrueba = nullptr;
    Popout* popoutResultado = nullptr;


    void actualizarPartida();
    void actualizarInterfazVida();
    void finalizarPartida(bool victoria);


    void crearInterfaz(int Panelx);
    QTimer* temporizadorNivel = nullptr;
    int tiempoRestante = 0;
    int tiempoInicial=60;

    QGraphicsTextItem* textoTiempo = nullptr;
    QGraphicsPixmapItem* itemReloj = nullptr;

    double posicionBaseRelojX = 0.0;
    double posicionBaseRelojY = 0.0;

    void iniciarCronometro(int segundos);
    void detenerCronometro();


    NivelConfiguracion config;
    QPushButton* btnAjustes = nullptr;
    bool pausado = false;
    bool elitesInvocados = false;

    QPixmap fondoPantalla;
    QPixmap fondoEscalado;
    bool tiempoExtraActivo = false;




};

#endif // VENTANAJUEGO_H


