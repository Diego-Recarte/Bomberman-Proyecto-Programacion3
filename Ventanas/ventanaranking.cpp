#include "ventanaranking.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QTableWidget>
#include <QPushButton>
#include <QHeaderView>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

#include "sistemausuarios.h"
#include "listausuarios.h"

VentanaRanking::VentanaRanking(SistemaUsuarios& sistema,QWidget* padre): QWidget(padre),sistemaUsuarios(sistema){
    setObjectName("pantallaRanking");


    setAttribute(Qt::WA_StyledBackground, true);

    setStyleSheet("QWidget#pantallaRanking { border-image: url(:/fondoranking) 0 0 0 0 stretch stretch; }");


    QVBoxLayout* principal = new QVBoxLayout(this);
    principal->setContentsMargins(30, 20, 30, 20);
    principal->setSpacing(20);



    etiquetaPrimero = new QLabel(this);
    etiquetaPrimero->setAlignment(Qt::AlignCenter);
    etiquetaPrimero->setStyleSheet(
        "font-size: 30px;"
        "font-weight: bold;"
        "color: black;"
        "background-color: rgba(241, 196, 15, 0.15);"
        "border: 3px solid #f1c40f;"
        "border-radius: 15px;"
        "padding: 20px;"
        );

    tablaRanking = new QTableWidget(this);
    tablaRanking->setColumnCount(5);
    tablaRanking->setHorizontalHeaderLabels({"POSICION", "NOMBRE", "NIVEL", "TROFEOS", "PUNTAJE"});
    tablaRanking->setStyleSheet(
        "QTableWidget {"
        "   background-color: #fffbe6;"
        "   color: #222222;"
        "   border: 3px solid #f1c40f;"
        "   border-radius: 12px;"
        "   gridline-color: #e0c96a;"
        "}"
        "QHeaderView::section {"
        "   background-color: #f7e9a0;"
        "   color: #222222;"
        "   font-weight: bold;"
        "   border: none;"
        "   padding: 8px;"
        "}"
        "QTableWidget::item {"
        "   padding: 8px;"
        "}"
        "QTableWidget::item:selected {"
        "   background-color: #f1c40f;"
        "   color: #222222;"
        "}"
        );
    tablaRanking->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tablaRanking->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tablaRanking->setSelectionBehavior(QAbstractItemView::SelectRows);
    tablaRanking->verticalHeader()->setVisible(false);


    QPushButton* btnVolver = new QPushButton("Volver", this);
    btnVolver->setStyleSheet(
        "QPushButton {"
        "   background-color: rgba(0, 0, 0, 130);"
        "   color: white;"
        "   border: 2px solid white;"
        "   border-radius: 12px;"
        "   font-size: 18px;"
        "   font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "   background-color: rgba(0, 0, 0, 170);"
        "}"
        "QPushButton:pressed {"
        "   background-color: rgba(0, 0, 0, 210);"
        "}"
    );
    btnVolver->setFixedWidth(180);


    connect( btnVolver, &QPushButton::clicked, this, &VentanaRanking::volverSolicitado );



    QHBoxLayout* filaCentral = new QHBoxLayout();
    filaCentral->addStretch();
    filaCentral->addWidget(etiquetaPrimero);
    filaCentral->addWidget(tablaRanking, 1);
    filaCentral->addStretch();

    principal->addLayout(filaCentral, 1);

    tablaRanking->setMaximumWidth(750);
    etiquetaPrimero->setMaximumWidth(280);
    etiquetaPrimero->setMinimumWidth(240);

    actualizarRanking();
}

void VentanaRanking::actualizarRanking()
{
    sistemaUsuarios.obtenerLista().ordenarPorPuntaje();

    const int cantidad = sistemaUsuarios.obtenerLista().obtenerCantidad();

    if (cantidad == 0) {
        etiquetaPrimero->setText("Todavía no hay jugadores registrados");
        tablaRanking->setRowCount(0);
        return;
    }

     NodoUsuario* primero = sistemaUsuarios.obtenerLista().obtenerPorIndice(0);

    etiquetaPrimero->setText( QString("1ER LUGAR\n\n%1\n\nPuntaje: %2").arg(QString::fromStdString(primero->usuario.obtenerNombre())).arg(primero->usuario.obtenerPuntaje()));

    const int filas = cantidad - 1;

    tablaRanking->setRowCount(filas);

    for (int indice = 1; indice < cantidad; ++indice) {
        NodoUsuario* usuario =sistemaUsuarios.obtenerLista().obtenerPorIndice(indice);

        int fila = indice - 1;

        tablaRanking->setItem(fila,0,new QTableWidgetItem(QString::number(indice + 1)));

        tablaRanking->setItem( fila, 1, new QTableWidgetItem( QString::fromStdString(usuario->usuario.obtenerNombre() ) ));

        tablaRanking->setItem(fila, 2,new QTableWidgetItem(QString::number(usuario->usuario.obtenerNivel())));

        tablaRanking->setItem( fila, 3,new QTableWidgetItem(QString::number(usuario->usuario.obtenerTrofeos()) ));

        tablaRanking->setItem(fila, 4,new QTableWidgetItem(QString::number(usuario->usuario.obtenerPuntaje()) ));
    }
}

void VentanaRanking::actualizarRankingRemoto(const QString& rankingJson)
{
    const QJsonDocument documento = QJsonDocument::fromJson(rankingJson.toUtf8());
    if (!documento.isArray()) {
        return;
    }

    const QJsonArray jugadores = documento.array();
    if (jugadores.isEmpty()) {
        etiquetaPrimero->setText("Todavía no hay jugadores registrados");
        tablaRanking->setRowCount(0);
        return;
    }

    const QJsonObject primero = jugadores.first().toObject();
    const QString nombrePrimero = primero.value(QStringLiteral("nombre")).toString();
    const int puntajePrimero = primero.value(QStringLiteral("nivel")).toInt() * primero.value(QStringLiteral("trofeos")).toInt();
    etiquetaPrimero->setText(QString("1er lugar\n%1\nPuntaje: %2").arg(nombrePrimero).arg(puntajePrimero));

    tablaRanking->setRowCount(static_cast<int>(jugadores.size()) - 1);
    for (qsizetype indice = 1; indice < jugadores.size(); ++indice) {
        const QJsonObject jugador = jugadores.at(indice).toObject();
        const int fila = static_cast<int>(indice - 1);
        const int nivel = jugador.value(QStringLiteral("nivel")).toInt();
        const int trofeos = jugador.value(QStringLiteral("trofeos")).toInt();

        tablaRanking->setItem(fila, 0, new QTableWidgetItem(QString::number(indice + 1)));
        tablaRanking->setItem(fila, 1, new QTableWidgetItem(jugador.value(QStringLiteral("nombre")).toString()));
        tablaRanking->setItem(fila, 2, new QTableWidgetItem(QString::number(nivel)));
        tablaRanking->setItem(fila, 3, new QTableWidgetItem(QString::number(trofeos)));
        tablaRanking->setItem(fila, 4, new QTableWidgetItem(QString::number(nivel * trofeos)));
    }
}
