#include "ClaseGrupal.h"
#include "Instructor.h"
#include "Cliente.h"
#include <sstream>

ClaseGrupal::ClaseGrupal()
    : capacidadMax(30), instructor(nullptr), matriculados(nullptr), cantMatriculados(0) {
    matriculados = new Cliente * [capacidadMax];
    for (int i = 0; i < capacidadMax; ++i) matriculados[i] = nullptr;
}

ClaseGrupal::ClaseGrupal(std::string co, std::string ti, std::string sal,
    std::string horar, int cmax)
    : codigo(co), tipo(ti), salon(sal), horario(horar),
    capacidadMax(cmax), instructor(nullptr), cantMatriculados(0) {
    if (capacidadMax <= 0) capacidadMax = 1;
    matriculados = new Cliente * [capacidadMax];
    for (int i = 0; i < capacidadMax; ++i) matriculados[i] = nullptr;
}

ClaseGrupal::~ClaseGrupal() {
    delete[] matriculados; // no borra Cliente*, no es dueño
}

void ClaseGrupal::setCodigo(std::string v) { codigo = std::move(v); }
void ClaseGrupal::setTipo(std::string v) { tipo = std::move(v); }
void ClaseGrupal::setSalon(std::string v) { salon = std::move(v); }
void ClaseGrupal::setHorario(std::string v) { horario = std::move(v); }
void ClaseGrupal::setCapacidadMax(int v) {
    if (v <= 0 || v < cantMatriculados) return; // evitar perder referencias
    if (v == capacidadMax) return;
    // realocar
    Cliente** nuevo = new Cliente * [v];
    for (int i = 0; i < v; ++i) nuevo[i] = (i < cantMatriculados ? matriculados[i] : nullptr);
    delete[] matriculados;
    matriculados = nuevo;
    capacidadMax = v;
}
bool ClaseGrupal::setInstructor(Instructor* ins) {
    if (!ins) return false;
    // Validar que el instructor tenga la especialidad == tipo de la clase
    std::string esp = tipo;
    if (!ins->tieneEspecialidad(&esp)) return false;
    instructor = ins;
    return true;
}


std::string ClaseGrupal::getCodigo() { return codigo; }
std::string ClaseGrupal::getTipo() { return tipo; }
std::string ClaseGrupal::getSalon() { return salon; }
std::string ClaseGrupal::getHorario() { return horario; }
int ClaseGrupal::getCapacidadMax() { return capacidadMax; }
Instructor* ClaseGrupal::getInstructor() { return instructor; }

bool ClaseGrupal::matricular(Cliente* c) {
    if (!c) return false;
    if (cantMatriculados >= capacidadMax) return false;
    // evitar duplicado
    for (int i = 0; i < cantMatriculados; ++i)
        if (matriculados[i] == c) return false;
    matriculados[cantMatriculados++] = c;
    return true;
}
bool ClaseGrupal::desmatricular(Cliente* c) {
    if (!c) return false;
    for (int i = 0; i < cantMatriculados; ++i) {
        if (matriculados[i] == c) {
            for (int j = i + 1; j < cantMatriculados; ++j)
                matriculados[j - 1] = matriculados[j];
            matriculados[--cantMatriculados] = nullptr;
            return true;
        }
    }
    return false;
}

std::string ClaseGrupal::listarMatriculados() {
    std::ostringstream s;
    s << "Matriculados (" << cantMatriculados << "): ";
    for (int i = 0; i < cantMatriculados; ++i) {
        s << (i ? ", " : "");
        s << "Cliente@" << matriculados[i]; // o nombre si tienes getNom()
    }
    return s.str();
}

std::string ClaseGrupal::toString() {
    std::ostringstream s;
    s << "Clase " << codigo << " | " << tipo << " | " << salon
        << " | " << horario << " | Cupo: " << cantMatriculados << "/" << capacidadMax;
    return s.str();
}
