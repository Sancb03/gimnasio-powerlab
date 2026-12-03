#include "SistemaG.h"
#include "Sucursal.h"
#include "Ejercicio.h"
#include "Cliente.h"
#include "Instructor.h"
#include "ClaseGrupal.h"
#include <sstream>

SistemaG::SistemaG() : cantSucursales(0), cantEjercicios(0) {
    for (int i = 0; i < 30; ++i) sucursales[i] = nullptr;
    for (int i = 0; i < 250; ++i) ejercicios[i] = nullptr;
}

SistemaG::~SistemaG() {
    for (int i = 0; i < cantSucursales; ++i) { delete sucursales[i]; sucursales[i] = nullptr; }
    for (int i = 0; i < cantEjercicios; ++i) { delete ejercicios[i]; ejercicios[i] = nullptr; }
}

bool SistemaG::agregarSucursal(Sucursal* s) {
    if (!s || cantSucursales >= 30) return false;
    sucursales[cantSucursales++] = s;
    return true;
}

Sucursal* SistemaG::buscarSucursalPorCodigo(const std::string& cod) {
    for (int i = 0; i < cantSucursales; ++i) {
        if (sucursales[i] && sucursales[i]->getCodigo() == cod) return sucursales[i];
    }
    return nullptr;
}

std::string SistemaG::listaDeSucursales() {
    std::ostringstream s;
    s << "Sucursales (" << cantSucursales << "): ";
    for (int i = 0; i < cantSucursales; ++i) {
        if (i) s << ", ";
        s << (sucursales[i]
            ? (sucursales[i]->getProvincia() + " - "
                + sucursales[i]->getCanton() + " - "
                + sucursales[i]->getCodigo())
            : "(null)");
    }
    return s.str();
}

Cliente* SistemaG::BuscarClientePorCedula(const std::string& ced) {
    for (int i = 0; i < cantSucursales; ++i) {
        if (!sucursales[i]) continue;
        Cliente* c = sucursales[i]->buscarClientePorCedula(ced);
        if (c) return c;
    }
    return nullptr;
}

Instructor* SistemaG::BuscarInstructorPorCedula(const std::string& ced) {
    for (int i = 0; i < cantSucursales; ++i) {
        if (!sucursales[i]) continue;
        Instructor* ins = sucursales[i]->buscarInstructorPorCedula(ced);
        if (ins) return ins;
    }
    return nullptr;
}

std::string SistemaG::listaDeClasesPorSucursal(const std::string& codSucursal) {
    Sucursal* s = buscarSucursalPorCodigo(codSucursal);
    if (!s) return "Sucursal no encontrada";
    return s->listarClases();
}

bool SistemaG::agregarEjercicio(Ejercicio* e) {
    if (!e || cantEjercicios >= 250) return false;
    ejercicios[cantEjercicios++] = e;
    return true;
}

std::string SistemaG::listarEjercicios() {
    std::ostringstream s;
    s << "Ejercicios (" << cantEjercicios << "): ";
    for (int i = 0; i < cantEjercicios; ++i) {
        if (i) s << " | ";
        s << (ejercicios[i] ? ejercicios[i]->toString() : "(null)");
    }
    return s.str();


}

Ejercicio* SistemaG::getEjercicio(const std::string& nombre) {
    for (int i = 0; i < cantEjercicios; ++i) {
        if (ejercicios[i] && ejercicios[i]->getNomE() == nombre) return ejercicios[i];
    }
    return nullptr;
}

bool SistemaG::agregarEjercicioBateria(Ejercicio* e) {
    return agregarEjercicio(e);
}

