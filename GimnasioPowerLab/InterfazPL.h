#pragma once

#include "Persona.h"
#include "Instructor.h"
#include "Cliente.h"
#include "Medicion.h"
#include "Ejercicio.h"
#include "ItemRutina.h"
#include "Rutina.h"
#include "ClaseGrupal.h"
#include "Sucursal.h"
#include "SistemaG.h"


class InterfazPL {
public:
    static void Interfaz();
private:
    static void SubMSucursales(SistemaG* sys);
    static void SubMClientes(SistemaG* sys);
    static void SubMInstructores(SistemaG* sys);
    static void SubMClasesGrupales(SistemaG* sys);
};

