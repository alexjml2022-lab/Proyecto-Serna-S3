/* Archivo de implementación de puntajes.
 * Usa herencia porque se nos olvidó usarlo en las demás clases
 * del proyecto.
 *
 * José Rodrigo Cisneros Murillo
 */
#ifndef PUNTAJE_HPP
#define PUNTAJE_HPP
#include "constantes.h"
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <ctime>

struct RegistroPuntaje
{
    std::string nombre;
    int puntos{0};
    std::string fecha;
};

//metodo que obtiene la fehca actual
inline std::string fecha_actual_str()
{
    std::time_t ahora{std::time(nullptr)};
    std::tm *tm_local{std::localtime(&ahora)};
    if (!tm_local)
    {
        return "0000-00-00";
    }
    char buf[16];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d", tm_local);
    return std::string(buf);
}

//metodo que recibe el nombre del archivo y carga su contenido
inline std::vector<RegistroPuntaje> cargar_registros(const std::string &rutaArchivo)
{
    std::vector<RegistroPuntaje> registros;
    std::ifstream in(rutaArchivo);
    if (!in.is_open())
    {
        return registros;
    }

    std::string linea;
    while (std::getline(in, linea))
    {
        if (linea.empty())
            continue;
        std::istringstream iss(linea);
        RegistroPuntaje reg;
        // Formato por linea: <nombre> <puntos> <fecha>
        if (iss >> reg.nombre >> reg.puntos >> reg.fecha)
        {
            registros.push_back(reg);
        }
    }
    return registros;
}

//funcion que toma el nobre del archivo, jugador y su puntaje para guardalo en el documento
inline void guardar_o_acumular_en_archivo(const std::string &rutaArchivo,
                                          const std::string &nombreJugador,
                                          int puntosGanados)
{
    std::vector<RegistroPuntaje> registros{cargar_registros(rutaArchivo)};
    std::string hoy{fecha_actual_str()};
    bool encontrado{false};

    for (RegistroPuntaje &reg : registros)
    {
        if (reg.nombre == nombreJugador)
        {
            reg.puntos += puntosGanados;
            reg.fecha = hoy;
            encontrado = true;
            break;
        }
    }

    if (!encontrado)
    {
        registros.push_back({nombreJugador, puntosGanados, hoy});
    }

    std::ofstream out(rutaArchivo, std::ios::out | std::ios::trunc);
    if (!out.is_open())
    {
        std::cerr << "No se pudo abrir el archivo de puntajes: " << rutaArchivo << "\n";
        return;
    }

    for (const RegistroPuntaje &reg : registros)
    {
        out << reg.nombre << " " << reg.puntos << " " << reg.fecha << "\n";
    }
}
//Clase abstracta de puntajes
class Puntaje
{
public:
    virtual void guardarPuntaje() const = 0;
    virtual int obtenerPuntaje() const = 0;
    ~Puntaje() = default;
};

//Clase de puntajes de jugador (el jugador pone su nombre)
class PuntajeJugador : public Puntaje
{
    int puntos{0};
    std::string nombre{constantes::Nombre_Default};
    std::string archivo{constantes::Archivo_Default};

public:
    PuntajeJugador(int p,
                   const std::string &nom = constantes::Nombre_Default,
                   const std::string &arch = constantes::Archivo_Default)
        : puntos(p),
          nombre(nom.empty() ? constantes::Nombre_Default : nom),
          archivo(arch.empty() ? constantes::Archivo_Default : arch)
    {
    }

    void guardarPuntaje() const override
    {
        guardar_o_acumular_en_archivo(archivo, nombre, puntos);
    }

    int obtenerPuntaje() const override
    {
        return puntos;
    }

    std::string obtenerNombre() const
    {
        return nombre;
    }
};

//Clase de puntaje de máquina (el nombre sale de constantes.h)
class PuntajeMaquina : public Puntaje
{
    int puntos{0};
    std::string archivo{constantes::Archivo_Default};

public:
    PuntajeMaquina(int p, const std::string &arch = constantes::Archivo_Default)
        : puntos(p),
          archivo(arch.empty() ? constantes::Archivo_Default : arch)
    {
    }

    void guardarPuntaje() const override
    {
        guardar_o_acumular_en_archivo(archivo, "TERMINATOR", puntos);
    }

    int obtenerPuntaje() const override
    {
        return puntos;
    }
};

#endif