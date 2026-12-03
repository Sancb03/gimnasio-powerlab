#pragma once
#include <string>

class Ejercicio {
private:
    std::string nomE;
    std::string zMuscular;

public:
    Ejercicio();
    Ejercicio(std::string, std::string);
    virtual ~Ejercicio();

    std::string getNomE();
    std::string getZMusc();
    void setNomE(std::string);
    void setZMusc(std::string);
    std::string toString();
};
