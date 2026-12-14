#ifndef CONTROLADORDELIVERY_H
#define CONTROLADORDELIVERY_H

#include "ModeloDelivery.h"
#include <string>
#include <vector>
#include <utility>

class ControladorDelivery {
public:
    explicit ControladorDelivery(ModeloDelivery& modelo);

    void iniciar();
    bool login(const std::string& usuario, const std::string& clave, std::string& rol);

    bool registrarTienda(const std::string& rolActual, const std::string& nombre, const std::string& dir,
                         double x, double y, const std::string& itemNom, double itemPrecio, std::string& error);
    bool registrarMensajero(const std::string& rolActual, const std::string& nombre, const std::string& vehiculo,
                            const std::string& dir, double x, double y, std::string& error);
    bool registrarCliente(const std::string& rolActual, const std::string& nombre, const std::string& dir,
                          double x, double y, std::string& error);

    std::vector<Establecimiento> listarTiendasOrdenadas(int clienteId) const;
    bool generarOrden(int clienteId, int tiendaId, const std::vector<std::pair<int, int>>& carrito,
                      Orden& ordenCreada, std::string& error);
    bool avanzarOrden(int ordenId, std::string& mensaje);

    std::vector<Orden> listarOrdenes(const std::string& filtroEstado) const;
    bool exportarSnapshot(const std::string& ruta) const;
    bool importarSnapshot(const std::string& ruta);

    const ModeloDelivery& modelo() const { return m_modelo; }

private:
    ModeloDelivery& m_modelo;
};

#endif