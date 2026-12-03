#include "Instructor.h"
#include <sstream>

Instructor::Instructor() : cantEspecialidades(0) {
    especialidades = new std::string * [8];
    for (int i = 0; i < 8; ++i) especialidades[i] = nullptr;
}
Instructor::~Instructor() {
    for (int i = 0; i < 8; ++i) {
        delete especialidades[i];
        especialidades[i] = nullptr;
    }
    delete[] especialidades;
}

std::string Instructor::InformeInstructor() {
    std::ostringstream s;
    s << InformacionGen() << "\n";
    s << "Especialidades (" << cantEspecialidades << "): ";
    for (int i = 0; i < cantEspecialidades; ++i) {
        if (i) s << ", ";
        s << *(especialidades[i]);
    }
    return s.str();
}

bool Instructor::agregarEspecialidad(std::string* esp) {
    if (!esp || esp->empty()) return false;
    if (cantEspecialidades >= 8) return false;
    for (int i = 0; i < cantEspecialidades; ++i) {
        if (*(especialidades[i]) == *esp) return false;
    }
    especialidades[cantEspecialidades] = new std::string(*esp);
    ++cantEspecialidades;
    return true;
}

bool Instructor::tieneEspecialidad(std::string* esp) {
    if (!esp) return false;
    for (int i = 0; i < cantEspecialidades; ++i) {
        if (*(especialidades[i]) == *esp) return true;
    }
    return false;
}
