#ifndef VENTANARANKING_H
#define VENTANARANKING_H

#include <QWidget>
#include <QString>

class QLabel;
class QTableWidget;
class SistemaUsuarios;

class VentanaRanking : public QWidget{
    Q_OBJECT

public:
    explicit VentanaRanking(SistemaUsuarios& sistema, QWidget* padre = nullptr);

    void actualizarRanking();
    void actualizarRankingRemoto(const QString& rankingJson);

signals:
    void volverSolicitado();

private:
    SistemaUsuarios& sistemaUsuarios;

    QLabel* etiquetaPrimero = nullptr;
    QTableWidget* tablaRanking = nullptr;
};

#endif
