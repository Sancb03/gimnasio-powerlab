#pragma once
#include <string>

class Instructor; // forward
class Cliente;    // forward

class ClaseGrupal {
private:
    std::string codigo;
    std::string tipo;
    std::string salon;
    std::string horario;
    int capacidadMax;

    Instructor* instructor;
    Cliente** matriculados;
    int         cantMatriculados;

public:
    ClaseGrupal();
    ClaseGrupal(std::string, std::string, std::string, std::string, int);
    virtual ~ClaseGrupal();

    void setCodigo(std::string);
    void setTipo(std::string);
    void setSalon(std::string);
    void setHorario(std::string);
    void setCapacidadMax(int);
    bool setInstructor(Instructor*);

    std::string getCodigo();
    std::string getTipo();
    std::string getSalon();
    std::string getHorario();
    int getCapacidadMax();
    Instructor* getInstructor();

    bool matricular(Cliente*);
    bool desmatricular(Cliente*);
    std::string listarMatriculados();
    std::string toString();
};
