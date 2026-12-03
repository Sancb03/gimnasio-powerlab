#include "Ejercicio.h"
#include <sstream>

Ejercicio::Ejercicio() = default;
Ejercicio::Ejercicio(std::string ne, std::string zm) : nomE(ne), zMuscular(zm) {}
Ejercicio::~Ejercicio() = default;

std::string Ejercicio::getNomE() { return nomE; }
std::string Ejercicio::getZMusc() { return zMuscular; }
void Ejercicio::setNomE(std::string ne) { nomE = ne; }
void Ejercicio::setZMusc(std::string zm) { zMuscular = zm; }

std::string Ejercicio::toString() {
    std::ostringstream s;
    s << "Ejercicio: " << nomE << " | Zona: " << zMuscular;
    return s.str();
}
