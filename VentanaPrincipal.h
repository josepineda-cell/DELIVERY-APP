#ifndef VENTANAPRINCIPAL_H
#define VENTANAPRINCIPAL_H

#include <QMainWindow>
#include <QComboBox>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QTableWidget>
#include <QTextEdit>
#include <QLabel>
#include <QGroupBox>
#include <QPushButton>
#include <string>
#include <vector>
#include <utility>
#include "ControladorDelivery.h"

class VentanaPrincipal : public QMainWindow {
    Q_OBJECT
public:
    explicit VentanaPrincipal(ControladorDelivery& ctrl, QWidget* parent = nullptr);

private slots:
    void onLogin();
    void onRegistrarTienda();
    void onRegistrarMensajero();
    void onRegistrarCliente();
    void onOrdenarTiendas();
    void onCargarMenuTienda();
    void onAgregarCarrito();
    void onCrearOrden();
    void onAvanzarEstado();
    void onFiltrarOrdenes();
    void onExportar();
    void onImportar();

private:
    ControladorDelivery& ctrl;
    std::string rolActual = "Invitado";
    std::vector<std::pair<int, int>> carritoActual;

    QLabel* lblUsuario;
    QLineEdit* txtUsuario;
    QLineEdit* txtClave;

    QGroupBox* grpTienda;
    QLineEdit* txtTiendaNom;
    QLineEdit* txtTiendaDir;
    QDoubleSpinBox* spnTiendaX;
    QDoubleSpinBox* spnTiendaY;
    QLineEdit* txtItemNom;
    QDoubleSpinBox* spnItemPrecio;
    QPushButton* btnAddT;

    QGroupBox* grpMens;
    QLineEdit* txtMensNom;
    QLineEdit* txtMensVeh;
    QLineEdit* txtMensDir;
    QDoubleSpinBox* spnMensX;
    QDoubleSpinBox* spnMensY;
    QPushButton* btnAddM;

    QGroupBox* grpCli;
    QLineEdit* txtCliNom;
    QLineEdit* txtCliDir;
    QDoubleSpinBox* spnCliX;
    QDoubleSpinBox* spnCliY;
    QPushButton* btnAddC;

    QGroupBox* grpPed;
    QComboBox* cmbCliente;
    QPushButton* btnOrdenarT;
    QComboBox* cmbTienda;
    QComboBox* cmbItem;
    QSpinBox* spnCantidad;
    QPushButton* btnAddCart;
    QTextEdit* txtCarrito;
    QPushButton* btnCrearOrden;

    QGroupBox* grpSim;
    QComboBox* cmbOrdenActiva;
    QPushButton* btnAvanzar;
    QComboBox* cmbFiltroEstado;
    QPushButton* btnFiltrar;
    QPushButton* btnExportar;
    QPushButton* btnImportar;

    QTableWidget* tblOrdenes;
    QTextEdit* txtBitacora;

    void actualizarEstadoPermisos();
    void refrescarCombosYTablas();
    void log(const QString& msg);
};

#endif