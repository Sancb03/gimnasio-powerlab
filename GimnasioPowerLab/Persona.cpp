#include "Persona.h"
#include <sstream>

Persona::Persona() : fnaci(0) {}
Persona::~Persona() = default;

std::string Persona::getCed() { return ced; }
std::string Persona::getNom() { return nom; }
std::string Persona::getTel() { return tel; }
std::string Persona::getCorreo() { return correo; }
int Persona::getFNaci() { return fnaci; }

void Persona::setCed(std::string Id) { ced = Id; }
void Persona::setNom(std::string n) { nom = n; }
void Persona::setTel(std::string t) { tel = t; }
void Persona::setCorreo(std::string c) { correo = c; }
void Persona::setFNaci(int f) { fnaci = f; }

std::string Persona::InformacionGen() {
    std::ostringstream s;
    s << "Cédula: " << ced << " | Nombre: " << nom
        << " | Tel: " << tel << " | Correo: " << correo
        << " | Nacimiento: " << fnaci;
    return s.str();
}
