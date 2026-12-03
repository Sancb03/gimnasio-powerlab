#include "ItemRutina.h"
#include "Ejercicio.h"
#include <sstream>

ItemRutina::ItemRutina() : ejercicio(nullptr), series(0), repeticiones(0) {}
ItemRutina::ItemRutina(Ejercicio* e, int s, int r)
    : ejercicio(e), series(s), repeticiones(r) {
}
ItemRutina::~ItemRutina() = default;

Ejercicio* ItemRutina::getEjercicio() { return ejercicio; }
int ItemRutina::getSeries() { return series; }
int ItemRutina::getRepeticiones() { return repeticiones; }

void ItemRutina::setEjercicio(Ejercicio* e) { ejercicio = e; }
void ItemRutina::setSeries(int s) { series = s; }
void ItemRutina::setRepeticiones(int r) { repeticiones = r; }

std::string ItemRutina::toStringRutina() {
    std::ostringstream s;
    s << (ejercicio ? ejercicio->toString() : "Ejercicio: (null)")
        << " | Series: " << series
        << " | Repeticiones: " << repeticiones;
    return s.str();
}
