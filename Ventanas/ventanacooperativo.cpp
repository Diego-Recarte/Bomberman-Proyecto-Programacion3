#include "ventanacooperativo.h"
#include "listasala.h"

#include <QCheckBox>
#include <QAbstractItemView>
#include <QHeaderView>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonParseError>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QStringList>
#include <QVBoxLayout>
#include <QHBoxLayout>

VentanaCooperativo::VentanaCooperativo(QWidget* padre) : QWidget(padre) {
    setObjectName(QStringLiteral("pantallaCooperativo"));
    setAttribute(Qt::WA_StyledBackground, true);
    setStyleSheet(QStringLiteral("QWidget#pantallaCooperativo { border-image: url(:/fondoseleccion) 0 0 0 0 stretch stretch; } QLabel { color: white; }"));

    auto* layout = new QVBoxLayout(this);
    auto* titulo = new QLabel(QStringLiteral("COOPERATIVO · SALAS"), this);
    titulo->setAlignment(Qt::AlignCenter);
    titulo->setStyleSheet(QStringLiteral("font-size: 34px; font-weight: bold;"));
    layout->addWidget(titulo);

    auto* crear = new QHBoxLayout();
    nombreSala = new QLineEdit(this);
    nombreSala->setPlaceholderText(QStringLiteral("Nombre de la sala"));
    maxJugadores = new QSpinBox(this);
    maxJugadores->setRange(2, 5);
    maxJugadores->setValue(5);
    maxJugadores->setPrefix(QStringLiteral("Cupo: "));
    inicioAutomatico = new QCheckBox(QStringLiteral("Iniciar al llenarse"), this);
    auto* botonCrear = new QPushButton(QStringLiteral("Crear sala"), this);
    crear->addWidget(nombreSala, 1);
    crear->addWidget(maxJugadores);
    crear->addWidget(inicioAutomatico);
    crear->addWidget(botonCrear);
    layout->addLayout(crear);

    tablaSalas = new QTableWidget(0, 4, this);
    tablaSalas->setHorizontalHeaderLabels({QStringLiteral("Sala"), QStringLiteral("Administrador"), QStringLiteral("Jugadores"), QStringLiteral("Inicio")});
    tablaSalas->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tablaSalas->setSelectionBehavior(QAbstractItemView::SelectRows);
    tablaSalas->setSelectionMode(QAbstractItemView::SingleSelection);
    tablaSalas->setEditTriggers(QAbstractItemView::NoEditTriggers);
    layout->addWidget(tablaSalas, 1);

    auto* acciones = new QHBoxLayout();
    auto* botonActualizar = new QPushButton(QStringLiteral("Actualizar salas"), this);
    botonUnirse = new QPushButton(QStringLiteral("Unirse"), this);
    acciones->addWidget(botonActualizar);
    acciones->addWidget(botonUnirse);
    layout->addLayout(acciones);

    etiquetaSala = new QLabel(QStringLiteral("No estás en una sala."), this);
    etiquetaEstado = new QLabel(this);
    etiquetaEstado->setWordWrap(true);
    layout->addWidget(etiquetaSala);
    layout->addWidget(etiquetaEstado);

    auto* controlesSala = new QHBoxLayout();
    botonIniciar = new QPushButton(QStringLiteral("Iniciar partida"), this);
    botonSalir = new QPushButton(QStringLiteral("Salir de sala"), this);
    auto* volver = new QPushButton(QStringLiteral("Volver"), this);
    controlesSala->addWidget(botonIniciar);
    controlesSala->addWidget(botonSalir);
    controlesSala->addStretch();
    controlesSala->addWidget(volver);
    layout->addLayout(controlesSala);

    connect(botonCrear, &QPushButton::clicked, this, &VentanaCooperativo::crearSala);
    connect(botonActualizar, &QPushButton::clicked, this, &VentanaCooperativo::listarSalasSolicitado);
    connect(botonUnirse, &QPushButton::clicked, this, &VentanaCooperativo::unirseSala);
    connect(botonSalir, &QPushButton::clicked, this, &VentanaCooperativo::salirSala);
    connect(botonIniciar, &QPushButton::clicked, this, &VentanaCooperativo::iniciarSala);
    connect(volver, &QPushButton::clicked, this, &VentanaCooperativo::volverSolicitado);
    botonIniciar->setEnabled(false);
    botonSalir->setEnabled(false);
}

void VentanaCooperativo::establecerUsuario(const QString& usuario) { usuarioActual = usuario; }

void VentanaCooperativo::crearSala() {
    emit crearSalaSolicitado(nombreSala->text().trimmed(), maxJugadores->value(), inicioAutomatico->isChecked());
}

void VentanaCooperativo::unirseSala() {
    const int fila = tablaSalas->currentRow();
    if (fila >= 0) emit unirseSalaSolicitado(tablaSalas->item(fila, 0)->data(Qt::UserRole).toString());
}

void VentanaCooperativo::salirSala() { emit salirSalaSolicitado(); }
void VentanaCooperativo::iniciarSala() { emit iniciarSalaSolicitado(); }

void VentanaCooperativo::actualizarListaSalas(const QString& json) {
    QJsonParseError error;
    const QJsonDocument documento = QJsonDocument::fromJson(json.toUtf8(), &error);
    if (error.error != QJsonParseError::NoError || !documento.isArray()) return;
    ListaSalas lista;
    for (const QJsonValue& valor : documento.array()) {
        const QJsonObject s = valor.toObject();
        lista.agregar(s.value(QStringLiteral("id")).toString(),
                      s.value(QStringLiteral("nombre")).toString(),
                      s.value(QStringLiteral("admin")).toString(),
                      s.value(QStringLiteral("jugadores")).toInt(),
                      s.value(QStringLiteral("maxJugadores")).toInt(),
                      s.value(QStringLiteral("inicioAutomatico")).toBool());
    }

    tablaSalas->setRowCount(lista.obtenerCantidad());
    int fila = 0;
    for (NodoSala* nodo = lista.obtenerPrimero(); nodo != nullptr; nodo = nodo->siguiente, ++fila) {
        auto* nombre = new QTableWidgetItem(nodo->nombre);
        nombre->setData(Qt::UserRole, nodo->id);
        tablaSalas->setItem(fila, 0, nombre);
        tablaSalas->setItem(fila, 1, new QTableWidgetItem(nodo->admin));
        tablaSalas->setItem(fila, 2, new QTableWidgetItem(QStringLiteral("%1/%2").arg(nodo->jugadores).arg(nodo->maxJugadores)));
        tablaSalas->setItem(fila, 3, new QTableWidgetItem(nodo->inicioAutomatico ? QStringLiteral("Automático") : QStringLiteral("Manual")));
    }
}

void VentanaCooperativo::procesarEventoSala(const QString& json) {
    QJsonParseError error;
    const QJsonDocument documento = QJsonDocument::fromJson(json.toUtf8(), &error);
    if (error.error != QJsonParseError::NoError || !documento.isObject()) return;
    const QJsonObject evento = documento.object();
    const QString tipo = evento.value(QStringLiteral("tipo")).toString();
    if (tipo == QStringLiteral("lista_salas")) {
        actualizarListaSalas(QString::fromUtf8(QJsonDocument(evento.value(QStringLiteral("salas")).toArray()).toJson(QJsonDocument::Compact)));
    } else if (tipo == QStringLiteral("sala_error")) {
        etiquetaEstado->setText(evento.value(QStringLiteral("mensaje")).toString());
    } else if (tipo == QStringLiteral("sala_cerrada")) {
        if (evento.value(QStringLiteral("id")).toString() == idSalaActual) {
            idSalaActual.clear();
            etiquetaSala->setText(QStringLiteral("El administrador cerró la sala."));
            botonIniciar->setEnabled(false);
            botonSalir->setEnabled(false);
        }
    } else if (tipo == QStringLiteral("sala_estado") || tipo == QStringLiteral("sala_iniciada")) {
        const QJsonObject sala = evento.value(QStringLiteral("sala")).toObject();
        const QJsonArray jugadores = sala.value(QStringLiteral("jugadores")).toArray();
        bool estoyDentro = false;
        for (const QJsonValue& jugador : jugadores) {
            if (jugador.toString() == usuarioActual) estoyDentro = true;
        }
        if (!estoyDentro) {
            if (sala.value(QStringLiteral("id")).toString() == idSalaActual) {
                idSalaActual.clear();
                soyAdmin = false;
                etiquetaSala->setText(QStringLiteral("Ya no estás en esta sala."));
                botonSalir->setEnabled(false);
                botonIniciar->setEnabled(false);
            }
            return;
        }

        idSalaActual = sala.value(QStringLiteral("id")).toString();
        soyAdmin = sala.value(QStringLiteral("admin")).toString() == usuarioActual;
        mostrarEstadoSala(sala);
        if (tipo == QStringLiteral("sala_iniciada")) emit partidaSolicitada(sala);
    }
}

void VentanaCooperativo::mostrarEstadoSala(const QJsonObject& sala) {
    const QJsonArray jugadores = sala.value(QStringLiteral("jugadores")).toArray();
    QStringList nombres;
    for (const QJsonValue& jugador : jugadores) nombres.append(jugador.toString());
    etiquetaSala->setText(QStringLiteral("%1 · %2/%3\nAdministrador: %4\nJugadores: %5\nInicio: %6")
        .arg(sala.value(QStringLiteral("nombre")).toString())
        .arg(jugadores.size()).arg(sala.value(QStringLiteral("maxJugadores")).toInt())
        .arg(sala.value(QStringLiteral("admin")).toString()).arg(nombres.join(QStringLiteral(", ")))
        .arg(sala.value(QStringLiteral("inicioAutomatico")).toBool() ? QStringLiteral("automático al llenarse") : QStringLiteral("manual por el administrador")));
    etiquetaEstado->clear();
    botonSalir->setEnabled(true);
    botonIniciar->setEnabled(soyAdmin && jugadores.size() >= 2
        && !sala.value(QStringLiteral("iniciada")).toBool()
        && !sala.value(QStringLiteral("inicioAutomatico")).toBool());
}
