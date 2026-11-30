#ifndef POPOUT_H
#define POPOUT_H

#include <QDialog>
#include <QString>

#include "../boton.h"

class Popout : public QDialog
{
    Q_OBJECT

public:
    explicit Popout(const QString& titulo, const QString& mensaje,
                    const QString& textoAccion, QWidget* padre = nullptr);

signals:
    void accionSolicitada();

private:
    Boton botonAccion;
};

#endif // POPOUT_H
