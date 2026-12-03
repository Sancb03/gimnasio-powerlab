# Gimnasio PowerLab — Sistema de gestión

Aplicación de consola en **C++** para administrar una cadena de gimnasios: sucursales, clientes, instructores, rutinas, mediciones corporales y clases grupales.

Proyecto en pareja del curso **Programación I**, Universidad Nacional de Costa Rica (2025).

## Funcionalidades

| Submenú | Qué permite |
|---|---|
| Sucursales | Registrar sucursales y sacar un reporte de IMC de los clientes de cada sucursal |
| Clientes | Inscribir clientes, asignarles instructor, registrar mediciones (peso, % de grasa, % de músculo, IMC) y ver su historial |
| Instructores | Registrar instructores por especialidad, armar una batería de ejercicios y **generar rutinas** para los clientes |
| Clases grupales | Crear clases, asignarles instructor y matricular clientes, respetando el cupo |

## Conceptos aplicados

- Programación orientada a objetos: clases, **herencia** (`Persona` → `Cliente` e `Instructor`), encapsulamiento y composición.
- **Memoria dinámica**: arreglos de punteros (`Cliente**`, `Instructor**`, `ClaseGrupal**`), constructores y destructores que liberan lo que cada clase posee.
- Validación de capacidad y de duplicados.
- El código está separado en capas: la interfaz (`InterfazPL`), el sistema (`SistemaG`) y las entidades.

## Estructura

```
GimnasioPowerLab.sln
GimnasioPowerLab/
├── PRINCIPAL.cpp          # main
├── InterfazPL.*           # menús de consola
├── SistemaG.*             # sistema general: sucursales y batería de ejercicios
├── Sucursal.*             # clientes, instructores y clases de una sucursal
├── Persona.* / Cliente.* / Instructor.*
├── Medicion.*             # mediciones corporales e IMC
├── Rutina.* / ItemRutina.* / Ejercicio.*
└── ClaseGrupal.*
```

## Cómo ejecutarlo

**Con Visual Studio 2022 (Windows):** abrí `GimnasioPowerLab.sln` y presioná `Ctrl + F5`.

**Desde la terminal:**

```bash
g++ -std=c++17 -o powerlab GimnasioPowerLab/*.cpp
./powerlab
```

> La interfaz usa `system("cls")` y `system("pause")`, así que está pensada para la consola de Windows. En Linux o macOS compila y funciona, pero no limpia la pantalla.

## Autores

- **Santiago Campos Briceño**
- Carlos Méndez Campos
