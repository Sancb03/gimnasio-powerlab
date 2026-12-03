#pragma once
#include <string>

class Medicion {
private:
    float mCintura;
    float mCadera;
    float mPecho;
    float mMuslo;
    std::string fecha;
    float peso;
    float estatura;
    float pGrasa;
    float pMusculo;

public:
    Medicion();
    virtual ~Medicion();

    void setFecha(std::string);
    void setMCintura(float);
    void setMCadera(float);
    void setMPecho(float);
    void setMMuslo(float);
    void setPeso(float);
    void setEstatura(float);
    void setPGrasa(float);
    void setPMusculo(float);

    std::string getFecha();
    float getMCintura();
    float getMCadera();
    float getMPecho();
    float getMMuslo();
    float getPeso();
    float getEstatura();
    float getPGrasa();
    float getPMusculo();

    float calcularIMC();
    std::string toString();
};
