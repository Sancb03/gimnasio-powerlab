#pragma once
#include <string>

class Ejercicio; // forward

class ItemRutina {
private:
    Ejercicio* ejercicio;
    int series;
    int repeticiones;

public:
    ItemRutina();
    ItemRutina(Ejercicio* e, int s, int r);
    virtual ~ItemRutina();

    Ejercicio* getEjercicio();
    int getSeries();
    int getRepeticiones();

    void setEjercicio(Ejercicio* e);
    void setSeries(int s);
    void setRepeticiones(int r);

    std::string toStringRutina();
};

