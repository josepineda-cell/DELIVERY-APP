#ifndef MODELODELIVERY_H
#define MODELODELIVERY_H

#include <string>
#include <vector>
#include <utility>
#include <QSqlDatabase>

struct Ubicacion {
    std::string direccion;
    double x = 0.0;
    double y = 0.0;

    double distanciaA(const Ubicacion& otra) const;
    std::string texto() const;
};

struct ItemMenu {
    int id = 0;
    std::string nombre;
    double precio = 0.0;
};

struct Establecimiento {
    int id = 0;
    std::string nombre;
    Ubicacion ubicacion;
    std::vector<ItemMenu> menu;
};

struct Mensajero {
    int id = 0;
    std::string nombre;
    std::string vehiculo;
    Ubicacion gps;
    bool disponible = true;
};

struct Cliente {
    int id = 0;
    std::string nombre;
    Ubicacion ubicacion;
};

struct LineaOrden {
    ItemMenu item;
    int cantidad = 0;
};

struct Orden {
    int id = 0;
    std::string fecha;
    std::string clienteNombre;
    Ubicacion clienteUbicacion;
    std::string establecimientoNombre;
    Ubicacion establecimientoUbicacion;
    std::string mensajeroNombre;
    std::vector<LineaOrden> carrito;
    double subtotal = 0.0;
    double distanciaTiendaClienteKm = 0.0;
    double distanciaKm = 0.0;
    double tarifa = 0.0;
    std::string estado = "Pendiente";
};

class GestorBD {
public:
    bool abrir(const std::string& rutaArchivo);
    void guardarEstablecimiento(const Establecimiento& e);
    void guardarMensajero(const Mensajero& m);
    void actualizarMensajero(const Mensajero& m);
    void guardarCliente(const Cliente& c);
    void guardarOrden(const Orden& o);
    void actualizarEstadoOrden(int ordenId, const std::string& nuevoEstado);
    std::vector<Establecimiento> cargarEstablecimientos();
    std::vector<Mensajero> cargarMensajeros();
    std::vector<Cliente> cargarClientes();
    std::vector<Orden> cargarOrdenes();

private:
    QSqlDatabase db;
    void crearTablas();
};

class SerializadorDelivery {
public:
    static bool exportarEstado(const std::string& ruta,
                               const std::vector<Establecimiento>& tiendas,
                               const std::vector<Mensajero>& mensajeros,
                               const std::vector<Cliente>& clientes,
                               const std::vector<Orden>& ordenes);

    static bool importarEstado(const std::string& ruta,
                               std::vector<Establecimiento>& tiendas,
                               std::vector<Mensajero>& mensajeros,
                               std::vector<Cliente>& clientes,
                               std::vector<Orden>& ordenes);
};

class ModeloDelivery {
public:
    static constexpr double TARIFA_BASE = 3.0;
    static constexpr double COSTO_POR_KM = 1.5;

    ModeloDelivery();

    void inicializarDatosDemo();
    bool validarLogin(const std::string& usuario, const std::string& clave, std::string& rolSalida) const;

    void agregarEstablecimiento(const std::string& nombre, const Ubicacion& ubi, const std::vector<ItemMenu>& menu);
    void agregarMensajero(const std::string& nombre, const std::string& vehiculo, const Ubicacion& gps, bool disp = true);
    void agregarCliente(const std::string& nombre, const Ubicacion& ubi);

    const Establecimiento* buscarEstablecimientoPorId(int id) const;
    std::vector<Establecimiento> tiendasOrdenadasPorDistancia(const Ubicacion& origen) const;
    int buscarMensajeroMasCercano(const Ubicacion& destino) const;

    Orden crearOrden(int clienteId, int establecimientoId, const std::vector<std::pair<int, int>>& pedidos);
    bool avanzarEstadoOrden(int ordenId, std::string& logPaso);
    std::vector<Orden> filtrarOrdenesPorEstado(const std::string& estado) const;

    bool guardarEnBD();
    bool cargarDesdeBD();
    bool exportarSerializado(const std::string& ruta) const;
    bool importarSerializado(const std::string& ruta);

    const std::vector<Establecimiento>& getEstablecimientos() const { return establecimientos; }
    const std::vector<Mensajero>& getMensajeros() const { return mensajeros; }
    const std::vector<Cliente>& getClientes() const { return clientes; }
    const std::vector<Orden>& getOrdenes() const { return ordenes; }

private:
    std::vector<Establecimiento> establecimientos;
    std::vector<Mensajero> mensajeros;
    std::vector<Cliente> clientes;
    std::vector<Orden> ordenes;
    GestorBD bd;
    int siguienteIdTienda = 1;
    int siguienteIdMensajero = 1;
    int siguienteIdCliente = 1;
    int siguienteIdOrden = 1;

    static std::string fechaHoraActual();
};

#endif