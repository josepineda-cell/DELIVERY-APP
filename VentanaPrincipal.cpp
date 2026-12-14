#include "VentanaPrincipal.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QMessageBox>
#include <QHeaderView>

VentanaPrincipal::VentanaPrincipal(ControladorDelivery& c, QWidget* parent)
    : QMainWindow(parent), ctrl(c) {
    ctrl.iniciar();

    QWidget* central = new QWidget(this);
    QVBoxLayout* mainLayout = new QVBoxLayout(central);

    QHBoxLayout* loginLayout = new QHBoxLayout;
    txtUsuario = new QLineEdit; txtUsuario->setPlaceholderText("Usuario (admin / operador)");
    txtClave = new QLineEdit; txtClave->setPlaceholderText("Clave (1234)"); txtClave->setEchoMode(QLineEdit::Password);
    QPushButton* btnLogin = new QPushButton("Iniciar Sesion");
    lblUsuario = new QLabel("Sesion: Invitado (inicie sesion para operar)");
    loginLayout->addWidget(txtUsuario);
    loginLayout->addWidget(txtClave);
    loginLayout->addWidget(btnLogin);
    loginLayout->addWidget(lblUsuario);
    mainLayout->addLayout(loginLayout);

    QHBoxLayout* regLayout = new QHBoxLayout;

    grpTienda = new QGroupBox("Establecimiento + Item (Admin)");
    QGridLayout* gT = new QGridLayout(grpTienda);
    txtTiendaNom = new QLineEdit; txtTiendaNom->setPlaceholderText("Nombre");
    txtTiendaDir = new QLineEdit; txtTiendaDir->setPlaceholderText("Direccion");
    spnTiendaX = new QDoubleSpinBox; spnTiendaX->setRange(-100, 100);
    spnTiendaY = new QDoubleSpinBox; spnTiendaY->setRange(-100, 100);
    txtItemNom = new QLineEdit; txtItemNom->setPlaceholderText("Plato/Producto");
    spnItemPrecio = new QDoubleSpinBox; spnItemPrecio->setRange(0, 9999);
    btnAddT = new QPushButton("Guardar Tienda");
    gT->addWidget(txtTiendaNom, 0, 0, 1, 2);
    gT->addWidget(txtTiendaDir, 1, 0, 1, 2);
    gT->addWidget(spnTiendaX, 2, 0); gT->addWidget(spnTiendaY, 2, 1);
    gT->addWidget(txtItemNom, 3, 0); gT->addWidget(spnItemPrecio, 3, 1);
    gT->addWidget(btnAddT, 4, 0, 1, 2);

    grpMens = new QGroupBox("Mensajero (Admin)");
    QGridLayout* gM = new QGridLayout(grpMens);
    txtMensNom = new QLineEdit; txtMensNom->setPlaceholderText("Nombre");
    txtMensVeh = new QLineEdit; txtMensVeh->setPlaceholderText("Vehiculo");
    txtMensDir = new QLineEdit; txtMensDir->setPlaceholderText("Ubicacion");
    spnMensX = new QDoubleSpinBox; spnMensX->setRange(-100, 100);
    spnMensY = new QDoubleSpinBox; spnMensY->setRange(-100, 100);
    btnAddM = new QPushButton("Guardar Mensajero");
    gM->addWidget(txtMensNom, 0, 0, 1, 2);
    gM->addWidget(txtMensVeh, 1, 0, 1, 2);
    gM->addWidget(txtMensDir, 2, 0, 1, 2);
    gM->addWidget(spnMensX, 3, 0); gM->addWidget(spnMensY, 3, 1);
    gM->addWidget(btnAddM, 4, 0, 1, 2);

    grpCli = new QGroupBox("Cliente (Admin)");
    QGridLayout* gC = new QGridLayout(grpCli);
    txtCliNom = new QLineEdit; txtCliNom->setPlaceholderText("Nombre");
    txtCliDir = new QLineEdit; txtCliDir->setPlaceholderText("Direccion");
    spnCliX = new QDoubleSpinBox; spnCliX->setRange(-100, 100);
    spnCliY = new QDoubleSpinBox; spnCliY->setRange(-100, 100);
    btnAddC = new QPushButton("Guardar Cliente");
    gC->addWidget(txtCliNom, 0, 0, 1, 2);
    gC->addWidget(txtCliDir, 1, 0, 1, 2);
    gC->addWidget(spnCliX, 2, 0); gC->addWidget(spnCliY, 2, 1);
    gC->addWidget(btnAddC, 3, 0, 1, 2);

    regLayout->addWidget(grpTienda);
    regLayout->addWidget(grpMens);
    regLayout->addWidget(grpCli);
    mainLayout->addLayout(regLayout);

    QHBoxLayout* pedLayout = new QHBoxLayout;

    grpPed = new QGroupBox("Nueva Orden y Carrito");
    QVBoxLayout* vP = new QVBoxLayout(grpPed);
    cmbCliente = new QComboBox;
    btnOrdenarT = new QPushButton("Ordenar Tiendas por Distancia (STL)");
    cmbTienda = new QComboBox;
    cmbItem = new QComboBox;
    spnCantidad = new QSpinBox; spnCantidad->setRange(1, 50);
    btnAddCart = new QPushButton("Agregar al Carrito");
    txtCarrito = new QTextEdit; txtCarrito->setReadOnly(true); txtCarrito->setMaximumHeight(90);
    btnCrearOrden = new QPushButton("Crear Orden y Asignar Mensajero");

    vP->addWidget(cmbCliente);
    vP->addWidget(btnOrdenarT);
    vP->addWidget(cmbTienda);
    vP->addWidget(cmbItem);
    vP->addWidget(spnCantidad);
    vP->addWidget(btnAddCart);
    vP->addWidget(txtCarrito);
    vP->addWidget(btnCrearOrden);

    grpSim = new QGroupBox("Seguimiento, Filtro y Serializacion");
    QVBoxLayout* vS = new QVBoxLayout(grpSim);
    cmbOrdenActiva = new QComboBox;
    btnAvanzar = new QPushButton("Avanzar Estado de Orden");

    cmbFiltroEstado = new QComboBox;
    cmbFiltroEstado->addItems({ "Todos", "Pendiente", "Preparando", "En camino", "Entregado" });
    btnFiltrar = new QPushButton("Filtrar Ordenes (STL)");

    QHBoxLayout* serLayout = new QHBoxLayout;
    btnExportar = new QPushButton("Exportar Serializado");
    btnImportar = new QPushButton("Importar Serializado");
    serLayout->addWidget(btnExportar);
    serLayout->addWidget(btnImportar);

    vS->addWidget(cmbOrdenActiva);
    vS->addWidget(btnAvanzar);
    vS->addWidget(cmbFiltroEstado);
    vS->addWidget(btnFiltrar);
    vS->addLayout(serLayout);

    pedLayout->addWidget(grpPed);
    pedLayout->addWidget(grpSim);
    mainLayout->addLayout(pedLayout);

    tblOrdenes = new QTableWidget(0, 8);
    tblOrdenes->setHorizontalHeaderLabels({ "ID", "Cliente", "Tienda", "Mensajero", "Dist T-C", "Dist Total", "Tarifa", "Estado" });
    tblOrdenes->horizontalHeader()->setStretchLastSection(true);
    mainLayout->addWidget(tblOrdenes);

    txtBitacora = new QTextEdit;
    txtBitacora->setReadOnly(true);
    txtBitacora->setMaximumHeight(110);
    mainLayout->addWidget(txtBitacora);

    setCentralWidget(central);
    setWindowTitle("Delivery Puno - POO II (Qt + MVC + STL + SQLite)");
    resize(1040, 740);

    connect(btnLogin, &QPushButton::clicked, this, &VentanaPrincipal::onLogin);
    connect(btnAddT, &QPushButton::clicked, this, &VentanaPrincipal::onRegistrarTienda);
    connect(btnAddM, &QPushButton::clicked, this, &VentanaPrincipal::onRegistrarMensajero);
    connect(btnAddC, &QPushButton::clicked, this, &VentanaPrincipal::onRegistrarCliente);
    connect(btnOrdenarT, &QPushButton::clicked, this, &VentanaPrincipal::onOrdenarTiendas);
    connect(cmbTienda, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &VentanaPrincipal::onCargarMenuTienda);
    connect(btnAddCart, &QPushButton::clicked, this, &VentanaPrincipal::onAgregarCarrito);
    connect(btnCrearOrden, &QPushButton::clicked, this, &VentanaPrincipal::onCrearOrden);
    connect(btnAvanzar, &QPushButton::clicked, this, &VentanaPrincipal::onAvanzarEstado);
    connect(btnFiltrar, &QPushButton::clicked, this, &VentanaPrincipal::onFiltrarOrdenes);
    connect(btnExportar, &QPushButton::clicked, this, &VentanaPrincipal::onExportar);
    connect(btnImportar, &QPushButton::clicked, this, &VentanaPrincipal::onImportar);

    actualizarEstadoPermisos();
    refrescarCombosYTablas();
}

void VentanaPrincipal::actualizarEstadoPermisos() {
    bool logueado = (rolActual == "Administrador" || rolActual == "Operador");
    bool esAdmin = (rolActual == "Administrador");

    grpTienda->setEnabled(esAdmin);
    grpMens->setEnabled(esAdmin);
    grpCli->setEnabled(esAdmin);

    grpPed->setEnabled(logueado);
    grpSim->setEnabled(logueado);
    tblOrdenes->setEnabled(logueado);
}

void VentanaPrincipal::log(const QString& msg) {
    txtBitacora->append(msg);
}

void VentanaPrincipal::onLogin() {
    std::string rol;
    if (ctrl.login(txtUsuario->text().trimmed().toStdString(), txtClave->text().toStdString(), rol)) {
        rolActual = rol;
        lblUsuario->setText("Sesion: " + QString::fromStdString(rolActual));
        actualizarEstadoPermisos();
        log("Acceso concedido como " + QString::fromStdString(rolActual));
    } else {
        QMessageBox::warning(this, "Login", "Credenciales incorrectas.");
    }
}

void VentanaPrincipal::onRegistrarTienda() {
    if (txtTiendaNom->text().trimmed().isEmpty()) return;
    std::string err;
    if (!ctrl.registrarTienda(rolActual,
                              txtTiendaNom->text().trimmed().toStdString(),
                              txtTiendaDir->text().trimmed().toStdString(),
                              spnTiendaX->value(), spnTiendaY->value(),
                              txtItemNom->text().trimmed().toStdString(), spnItemPrecio->value(), err)) {
        QMessageBox::warning(this, "Permisos", QString::fromStdString(err));
        return;
    }
    txtTiendaNom->clear(); txtTiendaDir->clear(); txtItemNom->clear();
    refrescarCombosYTablas();
    log("Tienda registrada en memoria y SQLite.");
}

void VentanaPrincipal::onRegistrarMensajero() {
    if (txtMensNom->text().trimmed().isEmpty()) return;
    std::string err;
    if (!ctrl.registrarMensajero(rolActual,
                                 txtMensNom->text().trimmed().toStdString(),
                                 txtMensVeh->text().trimmed().toStdString(),
                                 txtMensDir->text().trimmed().toStdString(),
                                 spnMensX->value(), spnMensY->value(), err)) {
        QMessageBox::warning(this, "Permisos", QString::fromStdString(err));
        return;
    }
    txtMensNom->clear(); txtMensVeh->clear(); txtMensDir->clear();
    log("Mensajero registrado en memoria y SQLite.");
}

void VentanaPrincipal::onRegistrarCliente() {
    if (txtCliNom->text().trimmed().isEmpty()) return;
    std::string err;
    if (!ctrl.registrarCliente(rolActual,
                               txtCliNom->text().trimmed().toStdString(),
                               txtCliDir->text().trimmed().toStdString(),
                               spnCliX->value(), spnCliY->value(), err)) {
        QMessageBox::warning(this, "Permisos", QString::fromStdString(err));
        return;
    }
    txtCliNom->clear(); txtCliDir->clear();
    refrescarCombosYTablas();
    log("Cliente registrado en memoria y SQLite.");
}

void VentanaPrincipal::onOrdenarTiendas() {
    int cliId = cmbCliente->currentData().toInt();
    auto ordenadas = ctrl.listarTiendasOrdenadas(cliId);
    cmbTienda->clear();
    for (const auto& t : ordenadas) {
        cmbTienda->addItem(QString::fromStdString(t.nombre + " [" + t.ubicacion.texto() + "]"), t.id);
    }
    onCargarMenuTienda();
    log("Establecimientos ordenados por cercania al cliente usando std::sort.");
}

void VentanaPrincipal::onCargarMenuTienda() {
    cmbItem->clear();
    int tiendaId = cmbTienda->currentData().toInt();
    const Establecimiento* t = ctrl.modelo().buscarEstablecimientoPorId(tiendaId);
    if (!t) return;
    for (const auto& it : t->menu) {
        QString label = QString("%1 - S/ %2").arg(QString::fromStdString(it.nombre)).arg(it.precio, 0, 'f', 2);
        cmbItem->addItem(label, it.id);
    }
}

void VentanaPrincipal::onAgregarCarrito() {
    int itemId = cmbItem->currentData().toInt();
    int cant = spnCantidad->value();
    if (itemId <= 0 || cant <= 0) return;
    carritoActual.push_back({ itemId, cant });
    txtCarrito->append(QString("Item ID %1 x%2").arg(itemId).arg(cant));
}

void VentanaPrincipal::onCrearOrden() {
    int cliId = cmbCliente->currentData().toInt();
    int tiendaId = cmbTienda->currentData().toInt();
    Orden creada;
    std::string err;
    if (!ctrl.generarOrden(cliId, tiendaId, carritoActual, creada, err)) {
        QMessageBox::warning(this, "Orden", QString::fromStdString(err));
        return;
    }
    carritoActual.clear();
    txtCarrito->clear();
    refrescarCombosYTablas();
    log(QString("Orden #%1 creada | Mensajero: %2 | Dist T-C: %3 km | Tarifa: S/ %4")
            .arg(creada.id)
            .arg(QString::fromStdString(creada.mensajeroNombre))
            .arg(creada.distanciaTiendaClienteKm, 0, 'f', 2)
            .arg(creada.tarifa, 0, 'f', 2));
}

void VentanaPrincipal::onAvanzarEstado() {
    int ordenId = cmbOrdenActiva->currentData().toInt();
    std::string msg;
    if (ctrl.avanzarOrden(ordenId, msg)) {
        onFiltrarOrdenes();
        refrescarCombosYTablas();
        log(QString::fromStdString(msg));
    } else {
        log(QString::fromStdString(msg));
    }
}

void VentanaPrincipal::onFiltrarOrdenes() {
    std::string filtro = cmbFiltroEstado->currentText().toStdString();
    auto lista = ctrl.listarOrdenes(filtro);
    tblOrdenes->setRowCount(static_cast<int>(lista.size()));
    for (int i = 0; i < static_cast<int>(lista.size()); ++i) {
        const auto& o = lista[static_cast<size_t>(i)];
        tblOrdenes->setItem(i, 0, new QTableWidgetItem(QString::number(o.id)));
        tblOrdenes->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(o.clienteNombre)));
        tblOrdenes->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(o.establecimientoNombre)));
        tblOrdenes->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(o.mensajeroNombre)));
        tblOrdenes->setItem(i, 4, new QTableWidgetItem(QString::number(o.distanciaTiendaClienteKm, 'f', 2)));
        tblOrdenes->setItem(i, 5, new QTableWidgetItem(QString::number(o.distanciaKm, 'f', 2)));
        tblOrdenes->setItem(i, 6, new QTableWidgetItem("S/ " + QString::number(o.tarifa, 'f', 2)));
        tblOrdenes->setItem(i, 7, new QTableWidgetItem(QString::fromStdString(o.estado)));
    }
}

void VentanaPrincipal::onExportar() {
    if (ctrl.exportarSnapshot("estado_delivery.txt")) {
        log("Estado serializado (incluyendo carritos) en estado_delivery.txt");
    } else {
        QMessageBox::warning(this, "Serializacion", "No se pudo exportar.");
    }
}

void VentanaPrincipal::onImportar() {
    if (ctrl.importarSnapshot("estado_delivery.txt")) {
        refrescarCombosYTablas();
        log("Estado deserializado desde estado_delivery.txt y sincronizado con SQLite.");
    } else {
        QMessageBox::warning(this, "Serializacion", "No se pudo importar.");
    }
}

void VentanaPrincipal::refrescarCombosYTablas() {
    cmbCliente->clear();
    for (const auto& c : ctrl.modelo().getClientes()) {
        cmbCliente->addItem(QString::fromStdString(c.nombre), c.id);
    }

    cmbTienda->clear();
    for (const auto& t : ctrl.modelo().getEstablecimientos()) {
        cmbTienda->addItem(QString::fromStdString(t.nombre), t.id);
    }
    onCargarMenuTienda();

    cmbOrdenActiva->clear();
    for (const auto& o : ctrl.modelo().getOrdenes()) {
        cmbOrdenActiva->addItem(QString("#%1 - %2 (%3)")
                                    .arg(o.id)
                                    .arg(QString::fromStdString(o.clienteNombre))
                                    .arg(QString::fromStdString(o.estado)), o.id);
    }

    onFiltrarOrdenes();
}