#include "ControladorDelivery.h"

ControladorDelivery::ControladorDelivery(ModeloDelivery& modelo) : m_modelo(modelo) {}

void ControladorDelivery::iniciar() {
    m_modelo.cargarDesdeBD();
    m_modelo.inicializarDatosDemo();
}

bool ControladorDelivery::login(const std::string& usuario, const std::string& clave, std::string& rol) {
    return m_modelo.validarLogin(usuario, clave, rol);
}

bool ControladorDelivery::registrarTienda(const std::string& rolActual, const std::string& nombre, const std::string& dir,
                                          double x, double y, const std::string& itemNom, double itemPrecio,
                                          std::string& error) {
    if (rolActual != "Administrador") {
        error = "Solo el rol Administrador puede registrar establecimientos.";
        return false;
    }
    std::vector<ItemMenu> items;
    if (!itemNom.empty() && itemPrecio > 0.0) {
        items.push_back({ 0, itemNom, itemPrecio });
    }
    m_modelo.agregarEstablecimiento(nombre, { dir, x, y }, items);
    return true;
}

bool ControladorDelivery::registrarMensajero(const std::string& rolActual, const std::string& nombre,
                                             const std::string& vehiculo, const std::string& dir,
                                             double x, double y, std::string& error) {
    if (rolActual != "Administrador") {
        error = "Solo el rol Administrador puede registrar mensajeros.";
        return false;
    }
    m_modelo.agregarMensajero(nombre, vehiculo, { dir, x, y }, true);
    return true;
}

bool ControladorDelivery::registrarCliente(const std::string& rolActual, const std::string& nombre,
                                           const std::string& dir, double x, double y, std::string& error) {
    if (rolActual != "Administrador") {
        error = "Solo el rol Administrador puede registrar clientes.";
        return false;
    }
    m_modelo.agregarCliente(nombre, { dir, x, y });
    return true;
}

std::vector<Establecimiento> ControladorDelivery::listarTiendasOrdenadas(int clienteId) const {
    const auto& clis = m_modelo.getClientes();
    for (const auto& c : clis) {
        if (c.id == clienteId) {
            return m_modelo.tiendasOrdenadasPorDistancia(c.ubicacion);
        }
    }
    return m_modelo.getEstablecimientos();
}

bool ControladorDelivery::generarOrden(int clienteId, int tiendaId,
                                       const std::vector<std::pair<int, int>>& carrito,
                                       Orden& ordenCreada, std::string& error) {
    if (carrito.empty()) {
        error = "El carrito esta vacio.";
        return false;
    }
    Orden o = m_modelo.crearOrden(clienteId, tiendaId, carrito);
    if (o.id == 0) {
        error = "No se pudo crear la orden (verifique mensajeros disponibles o datos).";
        return false;
    }
    ordenCreada = o;
    return true;
}

bool ControladorDelivery::avanzarOrden(int ordenId, std::string& mensaje) {
    return m_modelo.avanzarEstadoOrden(ordenId, mensaje);
}

std::vector<Orden> ControladorDelivery::listarOrdenes(const std::string& filtroEstado) const {
    return m_modelo.filtrarOrdenesPorEstado(filtroEstado);
}

bool ControladorDelivery::exportarSnapshot(const std::string& ruta) const {
    return m_modelo.exportarSerializado(ruta);
}

bool ControladorDelivery::importarSnapshot(const std::string& ruta) {
    return m_modelo.importarSerializado(ruta);
}