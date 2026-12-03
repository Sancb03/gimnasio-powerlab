#pragma once
#include <string>

class Persona {
private:
    std::string ced;
    std::string nom;
    std::string tel;
    std::string correo;
    int fnaci;

public:
    Persona();
    virtual ~Persona();

    std::string getCed();
    std::string getNom();
    std::string getTel();
    std::string getCorreo();
    int getFNaci();

    void setCed(std::string);
    void setNom(std::string);
    void setTel(std::string);
    void setCorreo(std::string);
    void setFNaci(int);

    std::string InformacionGen();
};
