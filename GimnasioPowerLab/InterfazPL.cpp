#include "InterfazPL.h"
#include<iostream>
#include<sstream>
using namespace std;

void InterfazPL::Interfaz() {
    SistemaG sistema;
    int op;
    do {
        std::cout << "--------------Menu Principal---------------\n"
            << "       Gestion de Gimnasios PowerLab       \n"
            << " (1) Submenu de Sucursales\n"
            << " (2) Submenu de Clientes\n"
            << " (3) Submenu de Instructores\n"
            << " (4) Submenu de Clases Grupales\n"
            << " (0) Salir\n"
            << "Ingrese la opcion que desea ejecutar: ";
        std::cin >> op;
        system("cls");

        switch (op) {
        case 1: SubMSucursales(&sistema); break;
        case 2: SubMClientes(&sistema); break;
        case 3: SubMInstructores(&sistema); break;
        case 4: SubMClasesGrupales(&sistema); break;
        case 0: std::cout << "Saliendo del Sistema...\n"; system("pause");
            system("cls"); break;
        default: std::cout << "Opcion invalida.\n"; system("pause");
            system("cls"); break;
        }
    } while (op != 0);
}


void InterfazPL::SubMSucursales(SistemaG* sys) {
    int op;
    do {
        std::cout << "----------Submenu Sucursales----------\n"
            << " (1) Ingresar Sucursal\n"
            << " (2) Mostrar Sucursales\n"
            << " (3) Reporte IMC por Sucursal\n"
            << " (0) Regresar\n"
            << "Ingrese la opcion: ";
        std::cin >> op;
        system("cls");

        switch (op) {
        case 1: {
            string codigo; string provincia, canton, correo, telefono;
            std::cout << "Codigo: "; std::cin >> codigo;
            std::cout << "Provincia: "; std::cin >> provincia;
            std::cout << "Canton: "; std::cin >> canton;
            std::cout << "Correo: "; std::cin >> correo;
            std::cout << "Telefono: "; std::cin >> telefono;
            Sucursal* s = new Sucursal(codigo, provincia, canton, correo, telefono);
            if (sys->agregarSucursal(s)) std::cout << "Sucursal registrada.\n";
            else std::cout << "No se pudo registrar (duplicada/capacidad).\n";
            system("pause");
            system("cls");
        } break;

        case 2: {
            std::cout << sys->listaDeSucursales() << "\n";
            system("pause");
            system("cls");
        } break;

        case 3: {
            std::cout << sys->listaDeSucursales() << "\n";
            string cod;
            std::cout << "Codigo de sucursal: "; std::cin >> cod;
            Sucursal* s = sys->buscarSucursalPorCodigo(cod);
            if (!s) std::cout << "Sucursal no encontrada.\n";
            else    std::cout << s->reporteIMC() << "\n";
            system("pause");
            system("cls");
        } break;

        case 0: break;
        default: std::cout << "Opcion invalida.\n"; system("pause");
            system("cls"); break;
        }
    } while (op != 0);
}

void InterfazPL::SubMClientes(SistemaG* sys) {
    int op;
    do {
        std::cout << "----------Submenu Clientes----------\n"
            << " (1) Incluir Cliente\n"
            << " (2) Asignar Instructor a Cliente\n"
            << " (3) Lista de Clientes por Sucursal\n"
            << " (4) Detalle de Cliente\n"
            << " (5) Registrar Medicion a Cliente\n"
            << " (6) Historial de Mediciones\n"
            << " (7) Ver Rutina de Cliente\n"
            << " (0) Regresar\n"
            << "Ingrese la opcion: ";
        std::cin >> op;
        system("cls");

        switch (op) {
        case 1: {
            std::cout << sys->listaDeSucursales() << "\n";
            string cod; std::cout << "Codigo sucursal: "; std::cin >> cod;
            Sucursal* s = sys->buscarSucursalPorCodigo(cod);
            if (!s) { std::cout << "Sucursal no existe.\n"; system("pause");
            system("cls"); break; }

            string nombre, cedula, telefono, correo, fIns;
            int edad; char sexo;
            std::cout << "Nombre: "; std::cin >> nombre;
            std::cout << "Cedula: "; std::cin >> cedula;
            std::cout << "Telefono: "; std::cin >> telefono;
            std::cout << "Correo: "; std::cin >> correo;
            std::cout << "Edad: "; std::cin >> edad;
            std::cout << "Fecha inscripcion(dd/mm/aaaa): "; std::cin >> fIns;
            std::cout << "Sexo (m/f): "; std::cin >> sexo;

            Cliente* c = new Cliente();
            c->setNom(nombre); c->setCed(cedula);
            c->setTel(telefono); c->setCorreo(correo);
            c->setFNaci(edad); c->setFechaInscri(fIns); c->setSexo(sexo);
            c->setHaceEjercicio(false); c->setSucursal(s);

            if (s->agregarCliente(*c)) { std::cout << "Cliente registrado.\n"; system("pause"); system("cls"); }
            else std::cout << "No se pudo registrar.\n"; system("pause");
            system("cls");
        } break;

        case 2: {
            std::cout << sys->listaDeSucursales() << "\n";
            string cod; std::cout << "Codigo sucursal: "; std::cin >> cod;
            Sucursal* s = sys->buscarSucursalPorCodigo(cod);
            if (!s) { std::cout << "Sucursal no existe.\n"; system("pause");
            system("cls"); break; }
            string cedC, cedI;
            std::cout << "Cedula cliente: "; std::cin >> cedC;
            std::cout << s->listarInstructores();
            std::cout << "\nCedula instructor: "; std::cin >> cedI;
            if (s->asignarInstructorACliente(cedC, cedI)) std::cout << "Instructor asignado.\n";
            else std::cout << "No se pudo asignar.\n";
            system("pause");
            system("cls");
        } break;

        case 3: {
            std::cout << sys->listaDeSucursales() << "\n";
            string cod; std::cout << "Codigo sucursal: "; std::cin >> cod;
            Sucursal* s = sys->buscarSucursalPorCodigo(cod);
            if (!s) std::cout << "Sucursal no existe.\n";
            else    std::cout << s->listarClientes() << "\n";
        } break;

        case 4: {
            std::cout << sys->listaDeSucursales() << "\n";
            string cod; std::cout << "Codigo sucursal: "; std::cin >> cod;
            Sucursal* s = sys->buscarSucursalPorCodigo(cod);
            if (!s) { std::cout << "Sucursal no existe.\n"; system("pause");
            system("cls"); break;
            }
            string ced; std::cout << "Cedula cliente: "; std::cin >> ced;
            std::cout << s->detalleCliente(ced) << "\n";
            system("pause");
            system("cls");
        } break;

        case 5: {
            std::cout << sys->listaDeSucursales() << "\n";
            string cod; std::cout << "Codigo sucursal: "; std::cin >> cod;
            Sucursal* s = sys->buscarSucursalPorCodigo(cod);
            if (!s) { std::cout << "Sucursal no existe.\n"; system("pause");
            system("cls"); break; }

            string ced; std::cout << "Cedula cliente: "; std::cin >> ced;
            Cliente* c = s->buscarClientePorCedula(ced);
            if (!c) { std::cout << "Cliente no existe.\n"; system("pause");
            system("cls"); break; }

            Medicion* m = new Medicion();
            string fecha; float peso, est, pg, pm, cinC, cadC;
            std::cout << "Fecha (dd/mm/aaaa): "; std::cin >> fecha;     m->setFecha(fecha);
            std::cout << "Peso (kg): ";           std::cin >> peso;     m->setPeso(peso);
            std::cout << "Estatura (m): ";        std::cin >> est;      m->setEstatura(est);
            std::cout << "% Grasa: ";             std::cin >> pg;       m->setPGrasa(pg);
            std::cout << "% Musculo: ";           std::cin >> pm;       m->setPMusculo(pm);
            std::cout << "cintura (cm): ";        std::cin >> cinC;     m->setMCintura(cinC);
            std::cout << "Cadera (cm): ";         std::cin >> cadC;     m->setMCadera(cadC);
            c->setMedicion(m); // mantiene ultimas 10
            std::cout << "Medicion registrada.\n";
            system("pause");
            system("cls");
        } break;

        case 6: {
            std::cout << sys->listaDeSucursales() << "\n";
            string cod; std::cout << "Codigo sucursal: "; std::cin >> cod;
            Sucursal* s = sys->buscarSucursalPorCodigo(cod);
            if (!s) { std::cout << "Sucursal no existe.\n"; system("pause");
            system("cls"); break; }
            string ced; std::cout << "Cedula cliente: "; std::cin >> ced;
            Cliente* c = s->buscarClientePorCedula(ced);
            if (!c) std::cout << "Cliente no existe.\n";
            else    std::cout << c->todasLasMediciones() << "\n";
            system("pause");
            system("cls");
        } break;

        case 7: {
            std::cout << sys->listaDeSucursales() << "\n";
            string cod; std::cout << "Codigo sucursal: "; std::cin >> cod;
            Sucursal* s = sys->buscarSucursalPorCodigo(cod);
            if (!s) { std::cout << "Sucursal no existe.\n"; system("pause");
            system("cls"); break; }
            string ced; std::cout << "Cedula cliente: "; std::cin >> ced;
            Cliente* c = s->buscarClientePorCedula(ced);
            if (!c || !c->getRutina()) std::cout << "Sin rutina.\n";
            else std::cout << c->getRutina()->mostrar() << "\n";
            system("pause");
            system("cls");
        } break;

        case 0: break;
        default: std::cout << "Opcion invalida.\n"; system("pause");
            system("cls"); break;
        }
    } while (op != 0);
}


void InterfazPL::SubMInstructores(SistemaG* sys) {
    int op;
    do {
        std::cout << "----------Submenu Instructores----------\n"
            << " (1) Incluir Instructor (en sucursal)\n"
            << " (2) Lista de Instructores por Sucursal\n"
            << " (3) Instructores por Especialidad\n"
            << " (4) Clientes por Instructor\n"
            << " (5) Ingresar Ejercicio a Bateria (Sistema)\n"
            << " (6) Generar Rutina (Sistema)\n"
            << " (0) Regresar\n"
            << "Ingrese la opcion: ";
        std::cin >> op;
        system("cls");

        switch (op) {
        case 1: {
            std::cout << sys->listaDeSucursales() << "\n";
            std::string cod; std::cout << "Codigo sucursal: "; std::cin >> cod;
            Sucursal* s = sys->buscarSucursalPorCodigo(cod);
            if (!s) { std::cout << "Sucursal no existe.\n"; system("pause");
            system("cls"); break; }

            Instructor* ins = new Instructor();
            std::string ced, nom, tel, cor; int fn;
            std::cout << "Cedula: "; std::cin >> ced;  ins->setCed(ced);
            std::cout << "Nombre: "; std::cin >> nom;  ins->setNom(nom);
            std::cout << "Telefono: "; std::cin >> tel; ins->setTel(tel);
            std::cout << "Correo: "; std::cin >> cor;   ins->setCorreo(cor);
            std::cout << "Edad: "; std::cin >> fn; ins->setFNaci(fn);

            std::cout << "Ingrese especialidades (0 para terminar):\n";
            std::cout << "Especialidades :\n -CrossFit\n -HIIT\n -TRX\n -Pesas\n -spinning\n -Cardio\n -Yoga\n -Zumba \n";
            while (true) {
                std::string e; std::cout << "Especialidad: "; std::cin >> e;
                if (e == "0") break;
                std::string* p = new std::string(e);
                if (!ins->agregarEspecialidad(p)) {
                    std::cout << "No agregada (duplicado/tope).\n";
                    delete p;
                }
            }
            if (s->agregarInstructor(*ins)) std::cout << "Instructor agregado.\n";
            else std::cout << "No se pudo agregar.\n";
            system("pause");
            system("cls");
        } break;

        case 2: {
            std::cout << sys->listaDeSucursales() << "\n";
            std::string cod; std::cout << "Codigo sucursal: "; std::cin >> cod;
            Sucursal* s = sys->buscarSucursalPorCodigo(cod);
            if (!s) std::cout << "Sucursal no existe.\n";
            else    std::cout << s->listarInstructores() << "\n";
            system("pause");
            system("cls");
        } break;

        case 3: {
            std::cout << sys->listaDeSucursales() << "\n";
            std::string cod; std::cout << "Codigo sucursal: "; std::cin >> cod;
            Sucursal* s = sys->buscarSucursalPorCodigo(cod);
            if (!s) { std::cout << "Sucursal no existe.\n"; system("pause");
            system("cls"); break; }
            std::string esp; std::cout << "Especialidad: "; std::cin >> esp;
            std::cout << s->listarInstructoresPorEspecialidad(esp) << "\n";
            system("pause");
            system("cls");
        } break;

        case 4: {
            std::cout << sys->listaDeSucursales() << "\n";
            std::string cod; std::cout << "Codigo sucursal: "; std::cin >> cod;
            Sucursal* s = sys->buscarSucursalPorCodigo(cod);
            if (!s) { std::cout << "Sucursal no existe.\n"; system("pause");
            system("cls"); break; }
            std::cout << s->listarInstructores();
            std::string cedI; std::cout << "\nCedula instructor: "; std::cin >> cedI;
            std::cout << s->listarClientesPorInstructor(cedI) << "\n";
            system("pause");
            system("cls");
        } break;

        case 5: {
            std::string nombre, area;
            std::cout << "Nombre ejercicio: "; std::cin >> nombre;
            std::cout << "Area (pecho_y_triceps/biceps/piernas/espalda): "; std::cin >> area;
            Ejercicio* e = new Ejercicio(nombre, area);
            if (sys->agregarEjercicioBateria(e)) std::cout << "Ejercicio agregado.\n";
            else std::cout << "No se pudo (capacidad).\n";
            system("pause");
            system("cls");
        } break;

        case 6: {
            std::cout << sys->listaDeSucursales() << "\n";
            std::string cod; std::cout << "Codigo sucursal: "; std::cin >> cod;
            Sucursal* s = sys->buscarSucursalPorCodigo(cod);
            if (!s) { std::cout << "Sucursal no existe.\n"; system("pause");
            system("cls"); break; }

            std::string ced; std::cout << "Cedula cliente: "; std::cin >> ced;
            Cliente* c = s->buscarClientePorCedula(ced);
            if (!c) { std::cout << "Cliente no existe.\n"; system("pause");
            system("cls"); break; }

            std::cout << "\n===== Rutina =====\n\n";

            // Crear la rutina UNA vez y llenar con items
            Rutina* RUTINA = new Rutina();

            int x = 1;
            while (x != 0) {
                std::cout << sys->listarEjercicios() << "\n\n";
                std::string NE;
                std::cout << "Ingrese el nombre del Ejercicio: "; std::cin >> NE;
                Ejercicio* E = sys->getEjercicio(NE);
                if (!E) {
                    std::cout << "Ejercicio no encontrado en la bateria.\n";
                    std::cout << "Desea intentar otro? si:1  no:0\n";
                    std::cin >> x;
                    system("cls");
                    continue;
                }

                int S; std::cout << "Series: "; std::cin >> S;
                int R; std::cout << "Repeticiones: "; std::cin >> R;

                ItemRutina* IT = new ItemRutina(E, S, R);
                if (!RUTINA->agregarItem(IT)) {
                    std::cout << "No se pudo agregar el item (capacidad llena).\n";
                    delete IT;
                }

                std::cout << "Desea agregar otro ejercicio?  si:1  no:0\n";
                std::cin >> x;
                system("cls");
            }

            c->setRutina(RUTINA);
            std::cout << "Rutina asignada al cliente.\n";
            system("pause");
            system("cls");
        } break;

        case 0: break;
        default: std::cout << "Opcion invalida.\n"; system("pause");
            system("cls"); break;
        }
    } while (op != 0);
}

/* ===================== Submenú Clases Grupales ===================== */
void InterfazPL::SubMClasesGrupales(SistemaG* sys) {
    int op;
    do {
        std::cout << "------Submenu Clases Grupales------\n"
            << " (1) Crear Clase Grupal\n"
            << " (2) Asignar Instructor a Clase\n"
            << " (3) Listar Clases (detalle)\n"
            << " (4) Matricular Cliente en Clase\n"
            << " (5) Ver Matriculados de una Clase\n"
            << " (0) Regresar\n"
            << "Ingrese la opcion: ";
        std::cin >> op;
        system("cls");

        switch (op) {
        case 1: {
            std::cout << sys->listaDeSucursales() << "\n";
            string codS; std::cout << "Codigo sucursal: "; std::cin >> codS;
            Sucursal* s = sys->buscarSucursalPorCodigo(codS);
            if (!s) { std::cout << "Sucursal no existe.\n"; system("pause");
            system("cls"); break; }
            string cod; string tipo, salon, hor; int cap;
            std::cout << "Codigo clase: "; std::cin >> cod;
            std::cout << "Tipo (especialidad): "; std::cin >> tipo;
            std::cout << "Salon: "; std::cin >> salon;
            std::cout << "Horario: "; std::cin >> hor;
            std::cout << "Capacidad max: "; std::cin >> cap;
            ClaseGrupal* cg = new ClaseGrupal(cod, tipo, salon, hor, cap);
            std::cout << s->listarInstructores();
            string cedI; std::cout << "Cedula instructor (0 para omitir): "; std::cin >> cedI;
            if (cedI != "0") {
                Instructor* ins = s->buscarInstructorPorCedula(cedI);
                if (!ins) std::cout << "Instructor no existe.\n";
                else if (!cg->setInstructor(ins))
                    std::cout << "Instructor sin especialidad requerida.\n";
            }
            if (s->agregarClase(*cg)) std::cout << "Clase creada.\n";
            else std::cout << "No se pudo crear.\n";
            system("pause");
            system("cls");
        } break;

        case 2: {
            std::cout << sys->listaDeSucursales() << "\n";
            string codS; std::cout << "Codigo sucursal: "; std::cin >> codS;
            Sucursal* s = sys->buscarSucursalPorCodigo(codS);
            if (!s) { std::cout << "Sucursal no existe.\n"; system("pause");
            system("cls"); break; }
            std::cout << s->listarClases();
            string cod; std::cout << "\nCodigo clase: "; std::cin >> cod;
            ClaseGrupal* cg = s->buscarClasePorCodigo(cod);
            if (!cg) { std::cout << "Clase no existe.\n"; system("pause");
            system("cls"); break; }
            string cedI; std::cout << "Cedula instructor: "; std::cin >> cedI;
            Instructor* ins = s->buscarInstructorPorCedula(cedI);
            if (!ins) { std::cout << "Instructor no existe.\n"; system("pause");
            system("cls"); break; }
            if (cg->setInstructor(ins)) std::cout << "Instructor asignado.\n";
            else std::cout << "Sin especialidad requerida.\n";
            system("pause");
            system("cls");
        } break;

        case 3: {
            std::cout << sys->listaDeSucursales() << "\n";
            string codS; std::cout << "Codigo sucursal: "; std::cin >> codS;
            Sucursal* s = sys->buscarSucursalPorCodigo(codS);
            if (!s) std::cout << "Sucursal no existe.\n";
            else    std::cout << s->listarClasesConDetalle() << "\n";
            system("pause");
            system("cls");
        } break;

        case 4: {
            std::cout << sys->listaDeSucursales() << "\n";
            string codS; std::cout << "Codigo sucursal: "; std::cin >> codS;
            Sucursal* s = sys->buscarSucursalPorCodigo(codS);
            if (!s) { std::cout << "Sucursal no existe.\n"; system("pause");
            system("cls"); break; }
            string ced; std::cout << "Cedula cliente: "; std::cin >> ced;
            std::cout << s->listarClases();
            string cod; std::cout << "\nCodigo clase: "; std::cin >> cod;
            if (s->matricularClienteEnClase(ced, cod)) std::cout << "Matricula realizada.\n";
            else std::cout << "No se pudo matricular.\n";
            system("pause");
            system("cls");
        } break;

        case 5: {
            std::cout << sys->listaDeSucursales() << "\n";
            string codS; std::cout << "Codigo sucursal: "; std::cin >> codS;
            Sucursal* s = sys->buscarSucursalPorCodigo(codS);
            if (!s) { std::cout << "Sucursal no existe.\n"; system("pause");
            system("cls"); break; }
            std::cout << s->listarClases();
            string cod; std::cout << "\nCodigo clase: "; std::cin >> cod;
            ClaseGrupal* cg = s->buscarClasePorCodigo(cod);
            if (!cg) std::cout << "Clase no existe.\n";
            else     std::cout << cg->listarMatriculados() << "\n";
            system("pause");
            system("cls");
        } break;

        case 0: break;
        default: std::cout << "Opcion invalida.\n"; system("pause");
            system("cls"); break;
        }
    } while (op != 0);
}
