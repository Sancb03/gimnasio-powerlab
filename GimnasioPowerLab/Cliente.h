#pragma once
#include <string>
#include "Persona.h"

class Instructor;   // forward
class Rutina;       // forward
class Medicion;     // forward
class Sucursal;     // forward
class ClaseGrupal;  // forward

class Cliente : public Persona {
private:
    Instructor* instructor;
    char        sexo;
    std::string fechaIscri;
    Medicion* mediciones[10];
    int         can;               // mediciones usadas
    Rutina* rutinaActual;      // dueño
    bool        HaceEjercicio;
    Sucursal* sucursal;
    ClaseGrupal* clasesgrupales[3];
    int         canGrupales;

public:
    Cliente();
    Cliente(char, std::string);
    virtual ~Cliente();

    void setSexo(char);
    void setFechaInscri(std::string);
    void setInstructor(Instructor*);
    void setRutina(Rutina*);          // Cliente asume propiedad de la rutina
    void setMedicion(Medicion*);      // agrega si hay espacio (Cliente es dueño)
    void setHaceEjercicio(bool);
    void setSucursal(Sucursal*);

    char getSexo();
    std::string getFechaInscri();
    Instructor* getInstructor();
    Rutina* getRutina();
    bool getHaceEjercicio();
    Sucursal* getSucursal();

    bool agregarClaseGrupal(ClaseGrupal*);
    bool quitarClaseGrupal(ClaseGrupal*);
    std::string listarClases();
    std::string todasLasMediciones();

    std::string toStringCliente(); // info + instructor + sucursal
};
