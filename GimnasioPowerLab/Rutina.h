#pragma once
#include <string>

class ItemRutina;
class Ejercicio;

class Rutina {
private:
    ItemRutina** rutina;
    int tam;
    int can;

public:
    Rutina();
    virtual ~Rutina();

    bool agregarItem(ItemRutina*);
    bool eliminarItem(Ejercicio*);
    std::string mostrar();
};
