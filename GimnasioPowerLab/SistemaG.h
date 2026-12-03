#pragma once
#include <string>

class Sucursal;
class Ejercicio;
class ClaseGrupal;
class Cliente;
class Instructor;

class SistemaG {
private:
    Sucursal* sucursales[30];
    int        cantSucursales;
    Ejercicio* ejercicios[250];
    int        cantEjercicios;

public:
    SistemaG();
    virtual ~SistemaG();

    bool agregarSucursal(Sucursal*);
    Sucursal* buscarSucursalPorCodigo(const std::string&);
    std::string listaDeSucursales();

    Cliente* BuscarClientePorCedula(const std::string&);
    Instructor* BuscarInstructorPorCedula(const std::string&);

    std::string listaDeClasesPorSucursal(const std::string& codSucursal);
    bool agregarEjercicio(Ejercicio*);
    std::string listarEjercicios();
    
    Ejercicio* getEjercicio(const std::string& nombre);
    bool agregarEjercicioBateria(Ejercicio* e);


};
