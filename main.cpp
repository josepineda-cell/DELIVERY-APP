#include <QApplication>
#include "ModeloDelivery.h"
#include "ControladorDelivery.h"
#include "VentanaPrincipal.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    ModeloDelivery modelo;
    ControladorDelivery controlador(modelo);
    VentanaPrincipal ventana(controlador);
    ventana.show();

    return app.exec();
}