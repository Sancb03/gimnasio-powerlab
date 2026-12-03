#pragma once
#include <string>
#include "Persona.h"

class Instructor : public Persona {
private:
    std::string** especialidades;
    int cantEspecialidades;

public:
    Instructor();
    virtual ~Instructor();

    std::string InformeInstructor();
    bool agregarEspecialidad(std::string* esp);
    bool tieneEspecialidad(std::string* esp);
};
