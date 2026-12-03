#include "Rutina.h"
#include "ItemRutina.h"
#include "Ejercicio.h"
#include <sstream>

Rutina::Rutina() : tam(50), can(0) {
    rutina = new ItemRutina * [tam];
    for (int i = 0; i < tam; ++i) rutina[i] = nullptr;
}

Rutina::~Rutina() {
    for (int i = 0; i < can; ++i) {
        delete rutina[i];
        rutina[i] = nullptr;
    }
    delete[] rutina;
}

bool Rutina::agregarItem(ItemRutina* e) {
    if (!e) return false;
    if (can >= tam) return false;
    rutina[can++] = e;
    return true;
}

bool Rutina::eliminarItem(Ejercicio* ej) {
    if (!ej) return false;
    for (int i = 0; i < can; ++i) {
        if (rutina[i] && rutina[i]->getEjercicio() == ej) {
            delete rutina[i];
            // compactar
            for (int j = i + 1; j < can; ++j) rutina[j - 1] = rutina[j];
            rutina[--can] = nullptr;
            return true;
        }
    }
    return false;
}

std::string Rutina::mostrar() {
    std::ostringstream s;
    s << "Rutina (" << can << " items)\n";
    for (int i = 0; i < can; ++i) {
        s << " - " << (rutina[i] ? rutina[i]->toStringRutina() : "(null)") << "\n";
    }
    return s.str();
}
