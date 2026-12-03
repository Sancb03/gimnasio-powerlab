#include "Cliente.h"
#include "Instructor.h"
#include "Rutina.h"
#include "Medicion.h"
#include "Sucursal.h"
#include "ClaseGrupal.h"
#include <sstream>

Cliente::Cliente()
    : instructor(nullptr), sexo('X'), fechaIscri("No hay fecha"),
    can(0), rutinaActual(nullptr), HaceEjercicio(false),
    sucursal(nullptr), canGrupales(0) {
    for (int i = 0; i < 10; ++i) mediciones[i] = nullptr;
    for (int j = 0; j < 3; ++j) clasesgrupales[j] = nullptr;
}

Cliente::Cliente(char s, std::string FI)
    : instructor(nullptr), sexo(s), fechaIscri(std::move(FI)),
    can(0), rutinaActual(nullptr), HaceEjercicio(false),
    sucursal(nullptr), canGrupales(0) {
    for (int i = 0; i < 10; ++i) mediciones[i] = nullptr;
    for (int j = 0; j < 3; ++j) clasesgrupales[j] = nullptr;
}

Cliente::~Cliente() {
    // Propietario de mediciones y rutina
    for (int i = 0; i < can; ++i) { delete mediciones[i]; mediciones[i] = nullptr; }
    delete rutinaActual; rutinaActual = nullptr;
}

void Cliente::setSexo(char s) { sexo = s; }
void Cliente::setFechaInscri(std::string f) { fechaIscri = std::move(f); }
void Cliente::setInstructor(Instructor* i) { instructor = i; }
void Cliente::setRutina(Rutina* r) { delete rutinaActual; rutinaActual = r; }
void Cliente::setMedicion(Medicion* m) {
    if (!m || can >= 10) return;
    mediciones[can++] = m;
}
void Cliente::setHaceEjercicio(bool v) { HaceEjercicio = v; }
void Cliente::setSucursal(Sucursal* s) { sucursal = s; }

char Cliente::getSexo() { return sexo; }
std::string Cliente::getFechaInscri() { return fechaIscri; }
Instructor* Cliente::getInstructor() { return instructor; }
Rutina* Cliente::getRutina() { return rutinaActual; }
bool Cliente::getHaceEjercicio() { return HaceEjercicio; }
Sucursal* Cliente::getSucursal() { return sucursal; }

bool Cliente::agregarClaseGrupal(ClaseGrupal* c) {
    if (!c || canGrupales >= 3) return false;
    for (int i = 0; i < canGrupales; ++i) if (clasesgrupales[i] == c) return false;
    clasesgrupales[canGrupales++] = c;
    return true;
}
bool Cliente::quitarClaseGrupal(ClaseGrupal* c) {
    if (!c) return false;
    for (int i = 0; i < canGrupales; ++i) {
        if (clasesgrupales[i] == c) {
            for (int j = i + 1; j < canGrupales; ++j) clasesgrupales[j - 1] = clasesgrupales[j];
            clasesgrupales[--canGrupales] = nullptr;
            return true;
        }
    }
    return false;
}

std::string Cliente::listarClases() {
    std::ostringstream s;
    s << "Clases del cliente (" << canGrupales << "): ";
    for (int i = 0; i < canGrupales; ++i) {
        s << (i ? ", " : "");
        s << (clasesgrupales[i] ? clasesgrupales[i]->getCodigo() : "(null)");
    }
    return s.str();
}

std::string Cliente::toStringCliente() {
    std::ostringstream s;
    s << InformacionGen() << "\n"
        << "Sexo: " << sexo << " | Inscripción: " << fechaIscri << "\n"
        << "Instructor: " << (instructor ? "sí" : "no")
        << " | Sucursal: " << (sucursal ? "sí" : "no")
        << " | Hace ejercicio: " << (HaceEjercicio ? "sí" : "no") << "\n"
        << listarClases();
    return s.str();
}

std::string Cliente::todasLasMediciones() {
    std::ostringstream s;
    if (can == 0) return "Sin mediciones";
    for (int i = 0; i < can; ++i) {
        s << (i ? "\n" : "") << (mediciones[i] ? mediciones[i]->toString() : "(null)");
    }
    return s.str();
}
