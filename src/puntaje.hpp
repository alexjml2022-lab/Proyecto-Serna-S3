#ifndef PUNTAJE_HPP
#define PUNTAJE_HPP
#include "constantes.h"
#include <iostream>
#include <string>
#include <fstream>

class Puntaje{
public:
    virtual void guardarPuntaje() const = 0;
    virtual int obtenerPuntaje() const = 0;
    ~Puntaje() = default;
};

class PuntajeJugador : public Puntaje{
    int puntos{ 0 };
    std::string nombre{ constantes::Nombre_Default };
    std::string archivo{ constantes::Archivo_Default };
public:
    PuntajeJugador(int p) : puntos(p){}
    
    void guardarPuntaje() const override{
	std::fstream file(constantes::Archivo_Default, std::ios::app);

	file << nombre << " " << puntos << "\n";

	file.close();
    }

    int obtenerPuntaje() const override{
	return puntos;
    }

    std::string obtenerNombre() const{
	return nombre;
    }
};

class PuntajeMaquina : public Puntaje{
    int puntos{ 0 };
    std::string archivo{ constantes::Archivo_Default };
public:
    PuntajeMaquina(int p) : puntos(p){}

    void guardarPuntaje() const override{
	std::fstream file(constantes::Archivo_Default, std::ios::app);

	file << "TERMINATOR " << puntos <<"\n";

	file.close();
    }
    
    int obtenerPuntaje() const override {
	return puntos;
    }
};

#endif
