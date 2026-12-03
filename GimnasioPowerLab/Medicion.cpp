#include "Medicion.h"
#include <sstream>

Medicion::Medicion()
    : mCintura(0), mCadera(0), mPecho(0), mMuslo(0),
    fecha(""), peso(0), estatura(0), pGrasa(0), pMusculo(0) {
}
Medicion::~Medicion() = default;

void Medicion::setFecha(std::string f) { fecha = std::move(f); }
void Medicion::setMCintura(float v) { mCintura = v; }
void Medicion::setMCadera(float v) { mCadera = v; }
void Medicion::setMPecho(float v) { mPecho = v; }
void Medicion::setMMuslo(float v) { mMuslo = v; }
void Medicion::setPeso(float v) { peso = v; }
void Medicion::setEstatura(float v) { estatura = v; }
void Medicion::setPGrasa(float v) { pGrasa = v; }
void Medicion::setPMusculo(float v) { pMusculo = v; }

std::string Medicion::getFecha() { return fecha; }
float Medicion::getMCintura() { return mCintura; }
float Medicion::getMCadera() { return mCadera; }
float Medicion::getMPecho() { return mPecho; }
float Medicion::getMMuslo() { return mMuslo; }
float Medicion::getPeso() { return peso; }
float Medicion::getEstatura() { return estatura; }
float Medicion::getPGrasa() { return pGrasa; }
float Medicion::getPMusculo() { return pMusculo; }

float Medicion::calcularIMC() {
    if (estatura <= 0) return 0.f;
    return peso / (estatura * estatura);
}

std::string Medicion::toString() {
    std::ostringstream s;
    s << "Fecha: " << fecha
        << " | Cintura: " << mCintura
        << " | Cadera: " << mCadera
        << " | Pecho: " << mPecho
        << " | Muslo: " << mMuslo
        << " | Peso: " << peso
        << " | Estatura: " << estatura
        << " | %Grasa: " << pGrasa
        << " | %Músculo: " << pMusculo
        << " | IMC: " << calcularIMC();
    return s.str();
}
