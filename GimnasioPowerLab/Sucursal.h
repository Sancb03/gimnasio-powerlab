#pragma once
#include <string>

class Cliente;
class Instructor;
class ClaseGrupal;

class Sucursal {
private:
    std::string codigo;
    std::string provincia;
    std::string canton;
    std::string correo;
    std::string telefono;

    Cliente** clientes;
    int           cantC;
    int           tamC;

    Instructor** instructores;
    int           cantI;
    int           tamI;

    ClaseGrupal** clases;
    int           cantCls;
    int           tamCls;

public:
    Sucursal();
    Sucursal(std::string cod, std::string prov, std::string cant,
        std::string corr, std::string tel);
    virtual ~Sucursal();

    // setters / getters
    void setCodigo(std::string);
    void setProvincia(std::string);
    void setCanton(std::string);
    void setCorreo(std::string);
    void setTelefono(std::string);

    std::string getCodigo();
    std::string getProvincia();
    std::string getCanton();
    std::string getCorreo();
    std::string getTelefono();

    // === Operaciones básicas ===
    bool agregarCliente(Cliente* c);
    bool agregarInstructor(Instructor* i);
    bool agregarClase(ClaseGrupal* cl);

    Cliente* buscarClientePorCedula(const std::string& ced);
    Instructor* buscarInstructorPorCedula(const std::string& ced);

    std::string listarClientes();
    std::string listarInstructores();
    std::string listarClases();

    // === Overloads “amigables” (cuando la interfaz pasa objetos, no punteros) ===
    bool agregarCliente(Cliente& cRef);
    bool agregarInstructor(Instructor& iRef);
    bool agregarClase(ClaseGrupal& cRef);

    // === Reportes / consultas extendidas usadas por InterfazPL ===
    std::string reporteIMC();                                 // toda la sucursal
    std::string reporteIMC(Cliente* c);                       // (opcional) por cliente
    std::string detalleCliente(const std::string& ced);
    std::string listarInstructoresPorEspecialidad(const std::string& esp);
    std::string listarClientesPorInstructor(const std::string& cedInstructor);

    // === Clases grupales ===
    ClaseGrupal* buscarClasePorCodigo(const std::string& codigoClase);
    std::string  listarClasesConDetalle();
    bool         matricularClienteEnClase(const std::string& cedCliente,
        const std::string& codClase);

    // === Clientes / Instructores (acciones) ===
    bool asignarInstructorACliente(const std::string& cedCliente,
        const std::string& cedInstructor);
};
