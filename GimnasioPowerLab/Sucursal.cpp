#include "Sucursal.h"
#include "Cliente.h"
#include "Instructor.h"
#include "ClaseGrupal.h"
#include <sstream>

// ================= Constructores / Destructor =================

Sucursal::Sucursal()
    : codigo(""), provincia(""), canton(""), correo(""), telefono(""),
    cantC(0), tamC(200), cantI(0), tamI(100), cantCls(0), tamCls(20) {
    clientes = new Cliente * [tamC];
    instructores = new Instructor * [tamI];
    clases = new ClaseGrupal * [tamCls];
    for (int i = 0; i < tamC; ++i) clientes[i] = nullptr;
    for (int i = 0; i < tamI; ++i) instructores[i] = nullptr;
    for (int i = 0; i < tamCls; ++i) clases[i] = nullptr;
}

Sucursal::Sucursal(std::string cod, std::string prov, std::string cant,
    std::string corr, std::string tel)
    : codigo(std::move(cod)), provincia(std::move(prov)), canton(std::move(cant)),
    correo(std::move(corr)), telefono(std::move(tel)),
    cantC(0), tamC(200), cantI(0), tamI(100), cantCls(0), tamCls(20) {
    clientes = new Cliente * [tamC];
    instructores = new Instructor * [tamI];
    clases = new ClaseGrupal * [tamCls];
    for (int i = 0; i < tamC; ++i) clientes[i] = nullptr;
    for (int i = 0; i < tamI; ++i) instructores[i] = nullptr;
    for (int i = 0; i < tamCls; ++i) clases[i] = nullptr;
}

Sucursal::~Sucursal() {
    for (int i = 0; i < cantC; ++i) { delete clientes[i];     clientes[i] = nullptr; }
    for (int i = 0; i < cantI; ++i) { delete instructores[i]; instructores[i] = nullptr; }
    for (int i = 0; i < cantCls; ++i) { delete clases[i];       clases[i] = nullptr; }
    delete[] clientes;
    delete[] instructores;
    delete[] clases;
}

// ================= Setters / Getters =================

void Sucursal::setCodigo(std::string v) { codigo = std::move(v); }
void Sucursal::setProvincia(std::string v) { provincia = std::move(v); }
void Sucursal::setCanton(std::string v) { canton = std::move(v); }
void Sucursal::setCorreo(std::string v) { correo = std::move(v); }
void Sucursal::setTelefono(std::string v) { telefono = std::move(v); }

std::string Sucursal::getCodigo() { return codigo; }
std::string Sucursal::getProvincia() { return provincia; }
std::string Sucursal::getCanton() { return canton; }
std::string Sucursal::getCorreo() { return correo; }
std::string Sucursal::getTelefono() { return telefono; }

// ================= Básicos (que el linker exige) =================

bool Sucursal::agregarCliente(Cliente* c) {
    if (!c || cantC >= tamC) return false;
    clientes[cantC++] = c;
    return true;
}

bool Sucursal::agregarInstructor(Instructor* i) {
    if (!i || cantI >= tamI) return false;
    instructores[cantI++] = i;
    return true;
}

bool Sucursal::agregarClase(ClaseGrupal* cl) {
    if (!cl || cantCls >= tamCls) return false;
    clases[cantCls++] = cl;
    return true;
}

Cliente* Sucursal::buscarClientePorCedula(const std::string& ced) {
    for (int i = 0; i < cantC; ++i) {
        if (clientes[i] && clientes[i]->getCed() == ced) return clientes[i];
    }
    return nullptr;
}

Instructor* Sucursal::buscarInstructorPorCedula(const std::string& ced) {
    for (int i = 0; i < cantI; ++i) {
        if (instructores[i] && instructores[i]->getCed() == ced) return instructores[i];
    }
    return nullptr;
}

std::string Sucursal::listarClientes() {
    std::ostringstream s;
    s << "Clientes (" << cantC << "): ";
    for (int i = 0; i < cantC; ++i) {
        if (i) s << ", ";
        s << (clientes[i] ? clientes[i]->getNom() : "(null)");
    }
    return s.str();
}

std::string Sucursal::listarInstructores() {
    std::ostringstream s;
    s << "Instructores (" << cantI << "): ";
    for (int i = 0; i < cantI; ++i) {
        if (i) s << ", ";
        s << (instructores[i] ? instructores[i]->getNom()+"-"+ instructores[i]->getCed() : "(null)");
    }
    return s.str();
}

std::string Sucursal::listarClases() {
    std::ostringstream s;
    s << "Clases (" << cantCls << "): ";
    for (int i = 0; i < cantCls; ++i) {
        if (i) s << ", ";
        s << (clases[i] ? clases[i]->getCodigo()+"-"+ clases[i]->getTipo() : "(null)");
    }
    return s.str();
}

// ================= Overloads (copia en heap) =================

bool Sucursal::agregarCliente(Cliente& cRef) { return agregarCliente(new Cliente(cRef)); }
bool Sucursal::agregarInstructor(Instructor& iRef) { return agregarInstructor(new Instructor(iRef)); }
bool Sucursal::agregarClase(ClaseGrupal& cRef) { return agregarClase(new ClaseGrupal(cRef)); }

// ================= Reportes / Consultas extendidas =================

std::string Sucursal::reporteIMC() {
    std::ostringstream s;
    if (cantC == 0) return "No hay clientes en la sucursal";
    for (int i = 0; i < cantC; ++i) {
        if (!clientes[i]) continue;
        if (i) s << "\n\n";
        s << "Cliente: " << clientes[i]->getNom()
            << " (" << clientes[i]->getCed() << ")\n";
        s << clientes[i]->todasLasMediciones();
    }
    return s.str();
}

// (opcional) por cliente: simplemente retorna todas sus mediciones
std::string Sucursal::reporteIMC(Cliente* c) {
    if (!c) return "Cliente nulo";
    return c->todasLasMediciones();
}

std::string Sucursal::detalleCliente(const std::string& ced) {
    Cliente* c = buscarClientePorCedula(ced);
    if (!c) return "Cliente no encontrado";
    std::ostringstream s;
    s << c->toStringCliente() << "\n" << c->todasLasMediciones();
    return s.str();
}

std::string Sucursal::listarInstructoresPorEspecialidad(const std::string& esp) {
    std::ostringstream s;
    int cont = 0;
    for (int i = 0; i < cantI; ++i) {
        if (!instructores[i]) continue;
        std::string tmp = esp;
        if (instructores[i]->tieneEspecialidad(&tmp)) {
            if (cont++) s << "\n";
            s << instructores[i]->InformacionGen();
        }
    }
    if (cont == 0) return "No hay instructores con esa especialidad";
    return s.str();
}

std::string Sucursal::listarClientesPorInstructor(const std::string& cedInstructor) {
    std::ostringstream s;
    int cont = 0;
    for (int i = 0; i < cantC; ++i) {
        if (!clientes[i]) continue;
        Instructor* ins = clientes[i]->getInstructor();
        if (ins && ins->getCed() == cedInstructor) {
            if (cont++) s << "\n";
            s << clientes[i]->toStringCliente();
        }
    }
    if (cont == 0) return "No hay clientes para ese instructor";
    return s.str();
}

// ================= Clases grupales =================

ClaseGrupal* Sucursal::buscarClasePorCodigo(const std::string& codigoClase) {
    for (int i = 0; i < cantCls; ++i) {
        if (clases[i] && clases[i]->getCodigo() == codigoClase) return clases[i];
    }
    return nullptr;
}

std::string Sucursal::listarClasesConDetalle() {
    std::ostringstream s;
    if (cantCls == 0) return "No hay clases";
    for (int i = 0; i < cantCls; ++i) {
        if (i) s << "\n";
        s << (clases[i] ? clases[i]->toString() : "(null)");
        if (clases[i]) s << " || " << clases[i]->listarMatriculados();
    }
    return s.str();
}

bool Sucursal::matricularClienteEnClase(const std::string& cedCliente,
    const std::string& codClase) {
    Cliente* cli = buscarClientePorCedula(cedCliente);
    if (!cli) return false;
    ClaseGrupal* cl = buscarClasePorCodigo(codClase);
    if (!cl) return false;
    return cl->matricular(cli);
}

// ================= Acciones Cliente/Instructor =================

bool Sucursal::asignarInstructorACliente(const std::string& cedCliente,
    const std::string& cedInstructor) {
    Cliente* c = buscarClientePorCedula(cedCliente);
    if (!c) return false;
    Instructor* ins = buscarInstructorPorCedula(cedInstructor);
    if (!ins) return false;
    c->setInstructor(ins);
    return true;
}

