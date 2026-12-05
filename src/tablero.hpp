// Este archivo define las operaciones básicas dentro del tablero
// como lo son mover bloques, programar ciertas posiciones,
// comparaciones y distancias manhattan

// Autor: Rodrigo Cisneros
// 23/Nov/2026
    
#ifndef TABLERO_HPP
#define TABLERO_HPP
#include "constantes.h"
#include <array>
#include <iostream>
#include <vector>
#include <cassert>
#include <string>
#include <cmath>
#include <cstdlib>

//Enumeración de posibles movimientos de una pieza
//en el tablero
enum class Movements{
    UP,
    DOWN,
    LEFT,
    RIGHT
};

//String de acuerdo al valor de enumeración
inline std::string MovementToString(Movements mv){
    switch(mv){
    case Movements::UP: return "UP";
    case Movements::DOWN: return "DOWN";
    case Movements::LEFT: return "LEFT";
    case Movements::RIGHT: return "RIGHT";
    default: return "";
    }
}


//Distancias manhattan
inline int manhattan(int ar, int ac, int br, int bc){
    return std::abs(ar - br) + std::abs(ac - bc);
}

/*
 * Clase de tablero, representación usando std::array, con funciones
 * para mover, comparar, sacar tablleros vecinos, encontrar 0.
 *
 * Tiene también método para calcular la heurística dado una posición
 * de tablero final
 */
class Tablero{
private:
    
    std::array<int, constantes::Tablero_Full_Size> Datos;

    constexpr bool validCoord(int r, int c) const {
	return
	    (r >= 0 && r < constantes::Tablero_Size) &&
	    (c >= 0 && c < constantes::Tablero_Size);
    }

    
public:
    
    Tablero(){
	Datos.fill(0);
    };

    Tablero(const Tablero &t){
	for(int i{ 0 }; i < constantes::Tablero_Full_Size; ++i){
	    Datos[i] = t.Datos[i];
	}
    }
    
    Tablero(int arr[constantes::Tablero_Full_Size]){
	for(auto i = 0; i < constantes::Tablero_Full_Size; ++i){
	    this->Datos[i] = arr[i];
	}
    }

    bool operator==(const Tablero &other) const = default;

    void moveTo(int rOrigin, int cOrigin, int rDest, int cDest){

	if(!validCoord(rOrigin, cOrigin) ||
	   !validCoord(rDest, cDest)
	    )
	    return;
	
	int tmp{ this->at(rDest, cDest) };

	this->at(rDest, cDest) = this->at(rOrigin, cOrigin);
	this->at(rOrigin, cOrigin) = tmp;
    }
    
    std::vector<Movements> possibleMoves(int r, int c) const {
	std::vector<Movements> mv;
	
	if(validCoord(r - 1, c)) mv.push_back(Movements::UP);
	if(validCoord(r + 1, c)) mv.push_back(Movements::DOWN);
	if(validCoord(r, c - 1)) mv.push_back(Movements::LEFT);
	if(validCoord(r, c + 1)) mv.push_back(Movements::RIGHT);

	return mv;
    }

    bool isEmpty(int r, int c){
	return this->at(r, c) == 0;
    }

    void print() const {
	for(int i = 0; i < constantes::Tablero_Size; ++i){
	    for(int j = 0; j < constantes::Tablero_Size; ++j){
		std::cout << this->pos(i, j) << " ";
	    }
	    std::cout << '\n';
	}
    }

    int &at(int r, int c){
	assert(validCoord(r, c) && "Coordenadas no-válidas");
	return Datos[r * constantes::Tablero_Size + c];
    }

    int pos(int r, int c) const{
	assert(validCoord(r, c) && "Coordenadas no-válidas");
	return Datos[r * constantes::Tablero_Size + c];
    }

    void findVal(int v, int &r, int &c) const {
	for(int i{ 0 }; i < constantes::Tablero_Size; ++i){
	    for(int j{ 0 }; j < constantes::Tablero_Size; ++j){
		if(this->pos(i, j) == v){
		    r = i;
		    c = j;
		    return;
		}
	    }
	}
	r = -1;
	c = -1;
	return;
    }

    void getZero(int &r, int &c) const {
	findVal(0, r, c);
    }

    int heuristic(const Tablero &objective) const {
	int h{ 0 };
	
	for(int i{ 0 }; i < constantes::Tablero_Size; ++i){
	    for(int j{ 0 }; j < constantes::Tablero_Size; ++j){
		int currR, currC;
		
		int val{ objective.pos(i, j) };
		
		if(val == 0) continue;
		
		findVal(val, currR, currC);

		h += manhattan(i, j, currR, currC);
		
	    }
	}

	return h;
    }

    std::vector<Tablero> vecinos() const {
	std::vector<Tablero> ans;

	int br, bc;
	getZero(br, bc);

	//Para algo sirvió programación competitiva
	//Chequen tremendo trucazo
	static const int dr[]{ -1, 1, 0, 0 };
	static const int dc[]{ 0, 0, -1, 1 };

	for (int k{ 0 }; k < 4; ++k) {
	    int nr{ br + dr[k] };
	    int nc{ bc + dc[k] };
	    
	    if (nr < 0 || nr >= constantes::Tablero_Size ||
		nc < 0 || nc >= constantes::Tablero_Size) continue;

	    Tablero copia{ *this };
	    int tmp{ copia.at(br, bc) };
	    
	    copia.at(br, bc) = copia.at(nr, nc);
	    copia.at(nr, nc) = tmp;
	    
	    ans.push_back(copia);
	}
	return ans;
    }
};

//Convierte el tablero de std::array a std::vector
inline std::vector<int> conv_Tab_Vec(const Tablero &t)
{
	std::vector<int> plano;
    plano.reserve(constantes::Tablero_Full_Size);
    for (int r = 0; r < constantes::Tablero_Size; ++r)
    {
        for (int c = 0; c < constantes::Tablero_Size; ++c)
        {
            plano.push_back(t.pos(r, c));
        }
    }
    return plano;
}

//Randomiza el tablero
inline std::vector<int> Tablero_Random(const Tablero &meta, int pasosMezcla = 30)
{
    Tablero actual = meta;
    for (int i = 0; i < pasosMezcla; ++i)
    {
		std::vector<Tablero> opciones = actual.vecinos();
        if (!opciones.empty())
        {
            int idx = rand() % static_cast<int>(opciones.size());
            actual = opciones[idx];
        }
    }
    return conv_Tab_Vec(actual);
}
#endif
