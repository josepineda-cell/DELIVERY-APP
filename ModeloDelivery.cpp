#include "ModeloDelivery.h"
#include <algorithm>
#include <cmath>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <QSqlQuery>
#include <QVariant>

namespace {
std::string fmt2(double v) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << v;
    return oss.str();
}
}

double Ubicacion::distanciaA(const Ubicacion& otra) const {
    return std::abs(x - otra.x) + std::abs(y - otra.y);
}

std::string Ubicacion::texto() const {
    return direccion + " (" + fmt2(x) + ", " + fmt2(y) + ")";
}

bool GestorBD::abrir(const std::string& rutaArchivo) {
    if (QSqlDatabase::contains("delivery_conn")) {
        db = QSqlDatabase::database("delivery_conn");
    } else {
        db = QSqlDatabase::addDatabase("QSQLITE", "delivery_conn");
    }
    db.setDatabaseName(QString::fromStdString(rutaArchivo));
    if (!db.open()) return false;
    crearTablas();
    return true;
}

void GestorBD::crearTablas() {
    QSqlQuery q(db);
    q.exec("CREATE TABLE IF NOT EXISTS establecimientos ("
           "id INTEGER PRIMARY KEY, nombre TEXT, dir TEXT, x REAL, y REAL)");
    q.exec("CREATE TABLE IF NOT EXISTS menu_items ("
           "id INTEGER, est_id INTEGER, nombre TEXT, precio REAL)");
    q.exec("CREATE TABLE IF NOT EXISTS mensajeros ("
           "id INTEGER PRIMARY KEY, nombre TEXT, vehiculo TEXT, dir TEXT, x REAL, y REAL, disponible INTEGER)");
    q.exec("CREATE TABLE IF NOT EXISTS clientes ("
           "id INTEGER PRIMARY KEY, nombre TEXT, dir TEXT, x REAL, y REAL)");
    q.exec("CREATE TABLE IF NOT EXISTS ordenes ("
           "id INTEGER PRIMARY KEY, fecha TEXT, cliente TEXT, tienda TEXT, mensajero TEXT, "
           "subtotal REAL, distancia_tc REAL, distancia REAL, tarifa REAL, estado TEXT)");
    q.exec("ALTER TABLE ordenes ADD COLUMN distancia_tc REAL DEFAULT 0.0");
}

void GestorBD::guardarEstablecimiento(const Establecimiento& e) {
    QSqlQuery q(db);
    q.prepare("INSERT OR REPLACE INTO establecimientos VALUES (?, ?, ?, ?, ?)");
    q.addBindValue(e.id);
    q.addBindValue(QString::fromStdString(e.nombre));
    q.addBindValue(QString::fromStdString(e.ubicacion.direccion));
    q.addBindValue(e.ubicacion.x);
    q.addBindValue(e.ubicacion.y);
    q.exec();

    QSqlQuery del(db);
    del.prepare("DELETE FROM menu_items WHERE est_id = ?");
    del.addBindValue(e.id);
    del.exec();

    for (const auto& item : e.menu) {
        QSqlQuery qi(db);
        qi.prepare("INSERT INTO menu_items VALUES (?, ?, ?, ?)");
        qi.addBindValue(item.id);
        qi.addBindValue(e.id);
        qi.addBindValue(QString::fromStdString(item.nombre));
        qi.addBindValue(item.precio);
        qi.exec();
    }
}

void GestorBD::guardarMensajero(const Mensajero& m) {
    QSqlQuery q(db);
    q.prepare("INSERT OR REPLACE INTO mensajeros VALUES (?, ?, ?, ?, ?, ?, ?)");
    q.addBindValue(m.id);
    q.addBindValue(QString::fromStdString(m.nombre));
    q.addBindValue(QString::fromStdString(m.vehiculo));
    q.addBindValue(QString::fromStdString(m.gps.direccion));
    q.addBindValue(m.gps.x);
    q.addBindValue(m.gps.y);
    q.addBindValue(m.disponible ? 1 : 0);
    q.exec();
}

void GestorBD::actualizarMensajero(const Mensajero& m) {
    guardarMensajero(m);
}

void GestorBD::guardarCliente(const Cliente& c) {
    QSqlQuery q(db);
    q.prepare("INSERT OR REPLACE INTO clientes VALUES (?, ?, ?, ?, ?)");
    q.addBindValue(c.id);
    q.addBindValue(QString::fromStdString(c.nombre));
    q.addBindValue(QString::fromStdString(c.ubicacion.direccion));
    q.addBindValue(c.ubicacion.x);
    q.addBindValue(c.ubicacion.y);
    q.exec();
}

void GestorBD::guardarOrden(const Orden& o) {
    QSqlQuery q(db);
    q.prepare("INSERT OR REPLACE INTO ordenes VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?)");
    q.addBindValue(o.id);
    q.addBindValue(QString::fromStdString(o.fecha));
    q.addBindValue(QString::fromStdString(o.clienteNombre));
    q.addBindValue(QString::fromStdString(o.establecimientoNombre));
    q.addBindValue(QString::fromStdString(o.mensajeroNombre));
    q.addBindValue(o.subtotal);
    q.addBindValue(o.distanciaTiendaClienteKm);
    q.addBindValue(o.distanciaKm);
    q.addBindValue(o.tarifa);
    q.addBindValue(QString::fromStdString(o.estado));
    q.exec();
}

void GestorBD::actualizarEstadoOrden(int ordenId, const std::string& nuevoEstado) {
    QSqlQuery q(db);
    q.prepare("UPDATE ordenes SET estado = ? WHERE id = ?");
    q.addBindValue(QString::fromStdString(nuevoEstado));
    q.addBindValue(ordenId);
    q.exec();
}

std::vector<Establecimiento> GestorBD::cargarEstablecimientos() {
    std::vector<Establecimiento> res;
    QSqlQuery q(db);
    q.exec("SELECT id, nombre, dir, x, y FROM establecimientos ORDER BY id");
    while (q.next()) {
        Establecimiento e;
        e.id = q.value(0).toInt();
        e.nombre = q.value(1).toString().toStdString();
        e.ubicacion = { q.value(2).toString().toStdString(), q.value(3).toDouble(), q.value(4).toDouble() };

        QSqlQuery qi(db);
        qi.prepare("SELECT id, nombre, precio FROM menu_items WHERE est_id = ? ORDER BY id");
        qi.addBindValue(e.id);
        qi.exec();
        while (qi.next()) {
            e.menu.push_back({ qi.value(0).toInt(), qi.value(1).toString().toStdString(), qi.value(2).toDouble() });
        }
        res.push_back(e);
    }
    return res;
}

std::vector<Mensajero> GestorBD::cargarMensajeros() {
    std::vector<Mensajero> res;
    QSqlQuery q(db);
    q.exec("SELECT id, nombre, vehiculo, dir, x, y, disponible FROM mensajeros ORDER BY id");
    while (q.next()) {
        Mensajero m;
        m.id = q.value(0).toInt();
        m.nombre = q.value(1).toString().toStdString();
        m.vehiculo = q.value(2).toString().toStdString();
        m.gps = { q.value(3).toString().toStdString(), q.value(4).toDouble(), q.value(5).toDouble() };
        m.disponible = q.value(6).toInt() != 0;
        res.push_back(m);
    }
    return res;
}

std::vector<Cliente> GestorBD::cargarClientes() {
    std::vector<Cliente> res;
    QSqlQuery q(db);
    q.exec("SELECT id, nombre, dir, x, y FROM clientes ORDER BY id");
    while (q.next()) {
        Cliente c;
        c.id = q.value(0).toInt();
        c.nombre = q.value(1).toString().toStdString();
        c.ubicacion = { q.value(2).toString().toStdString(), q.value(3).toDouble(), q.value(4).toDouble() };
        res.push_back(c);
    }
    return res;
}

std::vector<Orden> GestorBD::cargarOrdenes() {
    std::vector<Orden> res;
    QSqlQuery q(db);
    q.exec("SELECT id, fecha, cliente, tienda, mensajero, subtotal, distancia_tc, distancia, tarifa, estado FROM ordenes ORDER BY id");
    while (q.next()) {
        Orden o;
        o.id = q.value(0).toInt();
        o.fecha = q.value(1).toString().toStdString();
        o.clienteNombre = q.value(2).toString().toStdString();
        o.establecimientoNombre = q.value(3).toString().toStdString();
        o.mensajeroNombre = q.value(4).toString().toStdString();
        o.subtotal = q.value(5).toDouble();
        o.distanciaTiendaClienteKm = q.value(6).toDouble();
        o.distanciaKm = q.value(7).toDouble();
        o.tarifa = q.value(8).toDouble();
        o.estado = q.value(9).toString().toStdString();
        res.push_back(o);
    }
    return res;
}

bool SerializadorDelivery::exportarEstado(const std::string& ruta,
                                          const std::vector<Establecimiento>& tiendas,
                                          const std::vector<Mensajero>& mensajeros,
                                          const std::vector<Cliente>& clientes,
                                          const std::vector<Orden>& ordenes) {
    std::ofstream out(ruta);
    if (!out.is_open()) return false;

    out << "DELIVERY_SNAPSHOT_V2\n";
    out << "TIENDAS " << tiendas.size() << "\n";
    for (const auto& t : tiendas) {
        out << t.id << "|" << t.nombre << "|" << t.ubicacion.direccion << "|"
            << t.ubicacion.x << "|" << t.ubicacion.y << "|" << t.menu.size() << "\n";
        for (const auto& item : t.menu) {
            out << "ITEM|" << item.id << "|" << item.nombre << "|" << item.precio << "\n";
        }
    }

    out << "MENSAJEROS " << mensajeros.size() << "\n";
    for (const auto& m : mensajeros) {
        out << m.id << "|" << m.nombre << "|" << m.vehiculo << "|"
            << m.gps.direccion << "|" << m.gps.x << "|" << m.gps.y << "|"
            << (m.disponible ? 1 : 0) << "\n";
    }

    out << "CLIENTES " << clientes.size() << "\n";
    for (const auto& c : clientes) {
        out << c.id << "|" << c.nombre << "|" << c.ubicacion.direccion << "|"
            << c.ubicacion.x << "|" << c.ubicacion.y << "\n";
    }

    out << "ORDENES " << ordenes.size() << "\n";
    for (const auto& o : ordenes) {
        out << o.id << "|" << o.fecha << "|" << o.clienteNombre << "|"
            << o.clienteUbicacion.direccion << "|" << o.clienteUbicacion.x << "|" << o.clienteUbicacion.y << "|"
            << o.establecimientoNombre << "|"
            << o.establecimientoUbicacion.direccion << "|" << o.establecimientoUbicacion.x << "|" << o.establecimientoUbicacion.y << "|"
            << o.mensajeroNombre << "|" << o.subtotal << "|" << o.distanciaTiendaClienteKm << "|"
            << o.distanciaKm << "|" << o.tarifa << "|" << o.estado << "|" << o.carrito.size() << "\n";
        for (const auto& linea : o.carrito) {
            out << "LINEA|" << linea.item.id << "|" << linea.item.nombre << "|"
                << linea.item.precio << "|" << linea.cantidad << "\n";
        }
    }
    return true;
}

bool SerializadorDelivery::importarEstado(const std::string& ruta,
                                          std::vector<Establecimiento>& tiendas,
                                          std::vector<Mensajero>& mensajeros,
                                          std::vector<Cliente>& clientes,
                                          std::vector<Orden>& ordenes) {
    std::ifstream in(ruta);
    if (!in.is_open()) return false;

    std::string cabecera;
    if (!std::getline(in, cabecera) || cabecera != "DELIVERY_SNAPSHOT_V2") return false;

    std::vector<Establecimiento> nTiendas;
    std::vector<Mensajero> nMensajeros;
    std::vector<Cliente> nClientes;
    std::vector<Orden> nOrdenes;

    std::string tag;
    size_t count = 0;

    if (in >> tag >> count && tag == "TIENDAS") {
        in.ignore();
        for (size_t i = 0; i < count; ++i) {
            std::string linea;
            std::getline(in, linea);
            std::stringstream ss(linea);
            std::string tok;
            Establecimiento t;
            size_t nItems = 0;
            std::getline(ss, tok, '|'); t.id = std::stoi(tok);
            std::getline(ss, t.nombre, '|');
            std::getline(ss, t.ubicacion.direccion, '|');
            std::getline(ss, tok, '|'); t.ubicacion.x = std::stod(tok);
            std::getline(ss, tok, '|'); t.ubicacion.y = std::stod(tok);
            std::getline(ss, tok, '|'); nItems = std::stoul(tok);
            for (size_t k = 0; k < nItems; ++k) {
                std::string ilinea;
                std::getline(in, ilinea);
                std::stringstream iss(ilinea);
                std::string kind, idS, nom, prS;
                std::getline(iss, kind, '|');
                std::getline(iss, idS, '|');
                std::getline(iss, nom, '|');
                std::getline(iss, prS, '|');
                t.menu.push_back({ std::stoi(idS), nom, std::stod(prS) });
            }
            nTiendas.push_back(t);
        }
    }

    if (in >> tag >> count && tag == "MENSAJEROS") {
        in.ignore();
        for (size_t i = 0; i < count; ++i) {
            std::string linea;
            std::getline(in, linea);
            std::stringstream ss(linea);
            std::string tok;
            Mensajero m;
            std::getline(ss, tok, '|'); m.id = std::stoi(tok);
            std::getline(ss, m.nombre, '|');
            std::getline(ss, m.vehiculo, '|');
            std::getline(ss, m.gps.direccion, '|');
            std::getline(ss, tok, '|'); m.gps.x = std::stod(tok);
            std::getline(ss, tok, '|'); m.gps.y = std::stod(tok);
            std::getline(ss, tok, '|'); m.disponible = (std::stoi(tok) != 0);
            nMensajeros.push_back(m);
        }
    }

    if (in >> tag >> count && tag == "CLIENTES") {
        in.ignore();
        for (size_t i = 0; i < count; ++i) {
            std::string linea;
            std::getline(in, linea);
            std::stringstream ss(linea);
            std::string tok;
            Cliente c;
            std::getline(ss, tok, '|'); c.id = std::stoi(tok);
            std::getline(ss, c.nombre, '|');
            std::getline(ss, c.ubicacion.direccion, '|');
            std::getline(ss, tok, '|'); c.ubicacion.x = std::stod(tok);
            std::getline(ss, tok, '|'); c.ubicacion.y = std::stod(tok);
            nClientes.push_back(c);
        }
    }

    if (in >> tag >> count && tag == "ORDENES") {
        in.ignore();
        for (size_t i = 0; i < count; ++i) {
            std::string linea;
            std::getline(in, linea);
            std::stringstream ss(linea);
            std::string tok;
            Orden o;
            size_t nLineas = 0;
            std::getline(ss, tok, '|'); o.id = std::stoi(tok);
            std::getline(ss, o.fecha, '|');
            std::getline(ss, o.clienteNombre, '|');
            std::getline(ss, o.clienteUbicacion.direccion, '|');
            std::getline(ss, tok, '|'); o.clienteUbicacion.x = std::stod(tok);
            std::getline(ss, tok, '|'); o.clienteUbicacion.y = std::stod(tok);
            std::getline(ss, o.establecimientoNombre, '|');
            std::getline(ss, o.establecimientoUbicacion.direccion, '|');
            std::getline(ss, tok, '|'); o.establecimientoUbicacion.x = std::stod(tok);
            std::getline(ss, tok, '|'); o.establecimientoUbicacion.y = std::stod(tok);
            std::getline(ss, o.mensajeroNombre, '|');
            std::getline(ss, tok, '|'); o.subtotal = std::stod(tok);
            std::getline(ss, tok, '|'); o.distanciaTiendaClienteKm = std::stod(tok);
            std::getline(ss, tok, '|'); o.distanciaKm = std::stod(tok);
            std::getline(ss, tok, '|'); o.tarifa = std::stod(tok);
            std::getline(ss, o.estado, '|');
            std::getline(ss, tok, '|'); nLineas = std::stoul(tok);
            for (size_t k = 0; k < nLineas; ++k) {
                std::string llinea;
                std::getline(in, llinea);
                std::stringstream lss(llinea);
                std::string kind, idS, nom, prS, cantS;
                std::getline(lss, kind, '|');
                std::getline(lss, idS, '|');
                std::getline(lss, nom, '|');
                std::getline(lss, prS, '|');
                std::getline(lss, cantS, '|');
                o.carrito.push_back({ { std::stoi(idS), nom, std::stod(prS) }, std::stoi(cantS) });
            }
            nOrdenes.push_back(o);
        }
    }

    tiendas = std::move(nTiendas);
    mensajeros = std::move(nMensajeros);
    clientes = std::move(nClientes);
    ordenes = std::move(nOrdenes);
    return true;
}

ModeloDelivery::ModeloDelivery() {
    bd.abrir("delivery_puno.sqlite");
}

void ModeloDelivery::inicializarDatosDemo() {
    if (!establecimientos.empty() || !mensajeros.empty() || !clientes.empty()) return;

    agregarEstablecimiento("Pizzeria Altiplano", { "Jr. Lima 120", 2.0, 3.0 }, {
                                                                                 { 101, "Pizza Personal", 18.0 }, { 102, "Pizza Familiar", 42.0 }, { 103, "Lasagna", 22.5 }
                                                                             });
    agregarEstablecimiento("Polleria El Sol", { "Av. Simon Bolivar 340", 8.0, 2.0 }, {
                                                                                       { 201, "Cuarto de Pollo", 16.0 }, { 202, "Medio Pollo", 30.0 }, { 203, "Porcion de Papas", 8.0 }
                                                                                   });
    agregarEstablecimiento("Cafeteria Deustua", { "Jr. Deustua 215", 5.0, 9.0 }, {
                                                                                   { 301, "Cafe Americano", 6.0 }, { 302, "Sandwich Mixto", 10.0 }, { 303, "Torta Chocolate", 9.0 }
                                                                               });

    agregarMensajero("Luis", "Moto", { "Plaza de Armas", 3.0, 3.0 }, true);
    agregarMensajero("Rosa", "Bicicleta", { "Parque Pino", 9.0, 1.0 }, true);
    agregarMensajero("Pedro", "Moto", { "Terminal Terrestre", 1.0, 7.0 }, true);
    agregarMensajero("Marco", "Moto", { "Jr. Puno 80", 8.0, 3.0 }, false);

    agregarCliente("Carlos Quispe", { "Av. Floral 410", 6.5, 5.0 });
    guardarEnBD();
}

bool ModeloDelivery::validarLogin(const std::string& usuario, const std::string& clave, std::string& rolSalida) const {
    if (usuario == "admin" && clave == "1234") {
        rolSalida = "Administrador";
        return true;
    }
    if (usuario == "operador" && clave == "1234") {
        rolSalida = "Operador";
        return true;
    }
    return false;
}

void ModeloDelivery::agregarEstablecimiento(const std::string& nombre, const Ubicacion& ubi, const std::vector<ItemMenu>& menu) {
    Establecimiento e;
    e.id = siguienteIdTienda++;
    e.nombre = nombre;
    e.ubicacion = ubi;
    for (size_t i = 0; i < menu.size(); ++i) {
        ItemMenu it = menu[i];
        if (it.id <= 0) it.id = e.id * 100 + static_cast<int>(i) + 1;
        e.menu.push_back(it);
    }
    establecimientos.push_back(e);
    bd.guardarEstablecimiento(e);
}

void ModeloDelivery::agregarMensajero(const std::string& nombre, const std::string& vehiculo, const Ubicacion& gps, bool disp) {
    Mensajero m;
    m.id = siguienteIdMensajero++;
    m.nombre = nombre;
    m.vehiculo = vehiculo;
    m.gps = gps;
    m.disponible = disp;
    mensajeros.push_back(m);
    bd.guardarMensajero(m);
}

void ModeloDelivery::agregarCliente(const std::string& nombre, const Ubicacion& ubi) {
    Cliente c;
    c.id = siguienteIdCliente++;
    c.nombre = nombre;
    c.ubicacion = ubi;
    clientes.push_back(c);
    bd.guardarCliente(c);
}

const Establecimiento* ModeloDelivery::buscarEstablecimientoPorId(int id) const {
    auto it = std::find_if(establecimientos.begin(), establecimientos.end(),
                           [id](const Establecimiento& e) { return e.id == id; });
    return (it != establecimientos.end()) ? &(*it) : nullptr;
}

std::vector<Establecimiento> ModeloDelivery::tiendasOrdenadasPorDistancia(const Ubicacion& origen) const {
    std::vector<Establecimiento> copia = establecimientos;
    std::sort(copia.begin(), copia.end(),
              [&origen](const Establecimiento& a, const Establecimiento& b) {
                  return a.ubicacion.distanciaA(origen) < b.ubicacion.distanciaA(origen);
              });
    return copia;
}

int ModeloDelivery::buscarMensajeroMasCercano(const Ubicacion& destino) const {
    auto it = std::min_element(mensajeros.begin(), mensajeros.end(),
                               [&destino](const Mensajero& a, const Mensajero& b) {
                                   if (!a.disponible && !b.disponible) return false;
                                   if (!a.disponible) return false;
                                   if (!b.disponible) return true;
                                   return a.gps.distanciaA(destino) < b.gps.distanciaA(destino);
                               });
    if (it == mensajeros.end() || !it->disponible) return -1;
    return static_cast<int>(std::distance(mensajeros.begin(), it));
}

Orden ModeloDelivery::crearOrden(int clienteId, int establecimientoId, const std::vector<std::pair<int, int>>& pedidos) {
    Orden o;
    auto itCli = std::find_if(clientes.begin(), clientes.end(),
                              [clienteId](const Cliente& c) { return c.id == clienteId; });
    const Establecimiento* tienda = buscarEstablecimientoPorId(establecimientoId);
    if (itCli == clientes.end() || tienda == nullptr || pedidos.empty()) return o;

    int idxM = buscarMensajeroMasCercano(tienda->ubicacion);
    if (idxM == -1) return o;

    o.id = siguienteIdOrden++;
    o.fecha = fechaHoraActual();
    o.clienteNombre = itCli->nombre;
    o.clienteUbicacion = itCli->ubicacion;
    o.establecimientoNombre = tienda->nombre;
    o.establecimientoUbicacion = tienda->ubicacion;

    Mensajero& m = mensajeros[static_cast<size_t>(idxM)];
    o.mensajeroNombre = m.nombre + " (" + m.vehiculo + ")";

    for (const auto& par : pedidos) {
        auto itItem = std::find_if(tienda->menu.begin(), tienda->menu.end(),
                                   [&par](const ItemMenu& im) { return im.id == par.first; });
        if (itItem != tienda->menu.end() && par.second > 0) {
            o.carrito.push_back({ *itItem, par.second });
            o.subtotal += itItem->precio * par.second;
        }
    }
    if (o.carrito.empty()) return o;

    double dRecojo = m.gps.distanciaA(tienda->ubicacion);
    o.distanciaTiendaClienteKm = tienda->ubicacion.distanciaA(itCli->ubicacion);
    o.distanciaKm = dRecojo + o.distanciaTiendaClienteKm;
    o.tarifa = TARIFA_BASE + COSTO_POR_KM * o.distanciaKm;
    o.estado = "Pendiente";

    m.disponible = false;
    bd.actualizarMensajero(m);

    ordenes.push_back(o);
    bd.guardarOrden(o);
    return o;
}

bool ModeloDelivery::avanzarEstadoOrden(int ordenId, std::string& logPaso) {
    auto it = std::find_if(ordenes.begin(), ordenes.end(),
                           [ordenId](const Orden& o) { return o.id == ordenId; });
    if (it == ordenes.end()) return false;

    auto itM = std::find_if(mensajeros.begin(), mensajeros.end(),
                            [&it](const Mensajero& m) {
                                return it->mensajeroNombre.find(m.nombre) == 0;
                            });

    if (it->estado == "Pendiente") {
        it->estado = "Preparando";
        if (itM != mensajeros.end()) {
            itM->gps = it->establecimientoUbicacion;
            bd.actualizarMensajero(*itM);
        }
        logPaso = "Orden #" + std::to_string(it->id) + " -> Preparando (en local " + it->establecimientoUbicacion.texto() + ")";
    } else if (it->estado == "Preparando") {
        it->estado = "En camino";
        logPaso = "Orden #" + std::to_string(it->id) + " -> En camino hacia " + it->clienteUbicacion.texto();
    } else if (it->estado == "En camino") {
        it->estado = "Entregado";
        if (itM != mensajeros.end()) {
            itM->gps = it->clienteUbicacion;
            itM->disponible = true;
            bd.actualizarMensajero(*itM);
        }
        logPaso = "Orden #" + std::to_string(it->id) + " -> Entregado a " + it->clienteNombre + " (mensajero libre)";
    } else {
        logPaso = "Orden #" + std::to_string(it->id) + " ya esta Entregada.";
        return false;
    }

    bd.actualizarEstadoOrden(it->id, it->estado);
    return true;
}

std::vector<Orden> ModeloDelivery::filtrarOrdenesPorEstado(const std::string& estado) const {
    std::vector<Orden> res;
    if (estado == "Todos") {
        return ordenes;
    }
    std::copy_if(ordenes.begin(), ordenes.end(), std::back_inserter(res),
                 [&estado](const Orden& o) { return o.estado == estado; });
    return res;
}

bool ModeloDelivery::guardarEnBD() {
    for (const auto& t : establecimientos) bd.guardarEstablecimiento(t);
    for (const auto& m : mensajeros) bd.guardarMensajero(m);
    for (const auto& c : clientes) bd.guardarCliente(c);
    for (const auto& o : ordenes) bd.guardarOrden(o);
    return true;
}

bool ModeloDelivery::cargarDesdeBD() {
    establecimientos = bd.cargarEstablecimientos();
    mensajeros = bd.cargarMensajeros();
    clientes = bd.cargarClientes();
    ordenes = bd.cargarOrdenes();

    auto maxId = [](const auto& vec) {
        int mx = 0;
        for (const auto& x : vec) if (x.id > mx) mx = x.id;
        return mx + 1;
    };
    siguienteIdTienda = maxId(establecimientos);
    siguienteIdMensajero = maxId(mensajeros);
    siguienteIdCliente = maxId(clientes);
    siguienteIdOrden = maxId(ordenes);
    return true;
}

bool ModeloDelivery::exportarSerializado(const std::string& ruta) const {
    return SerializadorDelivery::exportarEstado(ruta, establecimientos, mensajeros, clientes, ordenes);
}

bool ModeloDelivery::importarSerializado(const std::string& ruta) {
    bool ok = SerializadorDelivery::importarEstado(ruta, establecimientos, mensajeros, clientes, ordenes);
    if (ok) {
        guardarEnBD();
        auto maxId = [](const auto& vec) {
            int mx = 0;
            for (const auto& x : vec) if (x.id > mx) mx = x.id;
            return mx + 1;
        };
        siguienteIdTienda = maxId(establecimientos);
        siguienteIdMensajero = maxId(mensajeros);
        siguienteIdCliente = maxId(clientes);
        siguienteIdOrden = maxId(ordenes);
    }
    return ok;
}

std::string ModeloDelivery::fechaHoraActual() {
    std::time_t t = std::time(nullptr);
    char buf[32];
    std::strftime(buf, sizeof(buf), "%d/%m/%Y %H:%M:%S", std::localtime(&t));
    return std::string(buf);
}