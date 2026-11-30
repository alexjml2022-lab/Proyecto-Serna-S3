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

enum class Movements{
    UP,
    DOWN,
    LEFT,
    RIGHT
};

inline std::string MovementToString(Movements mv){
    switch(mv){
    case Movements::UP: return "UP";
    case Movements::DOWN: return "DOWN";
    case Movements::LEFT: return "LEFT";
    case Movements::RIGHT: return "RIGHT";
    default: return "";
    }
}

inline int manhattan(int ar, int ac, int br, int bc){
    return std::abs(ar - br) + std::abs(ac - bc);
}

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

    void moveTo(int rOrigin, int cOrigin, int rDest, int cDest){

	if(!validCoord(rOrigin, cOrigin) ||
	   !validCoord(rDest, cDest)
	    )
	    return;
	
	int tmp{ this->at(rDest, cDest) };

	this->at(rDest, cDest) = this->at(rOrigin, cOrigin);
	this->at(rOrigin, cOrigin) = tmp;
    }
    
    std::vector<Movements> possibleMoves(int r, int c)  {
	std::vector<Movements> mv;
	
	if(validCoord(r - 1, c) && at(r - 1, c) == 0) mv.push_back(Movements::UP);
	if(validCoord(r + 1, c) && at(r + 1, c) == 0) mv.push_back(Movements::DOWN);
	if(validCoord(r, c - 1) && at(r, c - 1) == 0) mv.push_back(Movements::LEFT);
	if(validCoord(r, c + 1) && at(r, c + 1) == 0) mv.push_back(Movements::RIGHT);

	return mv;
    }

    bool isEmpty(int r, int c){
	return this->at(r, c) == 0;
    }

    void print() {
	for(int i = 0; i < constantes::Tablero_Size; ++i){
	    for(int j = 0; j < constantes::Tablero_Size; ++j){
		std::cout << this->at(i, j) << " ";
	    }
	    std::cout << '\n';
	}
    }

    int &at(int r, int c){
	assert(validCoord(r, c) && "Coordenadas no-válidas");
	return Datos[r * constantes::Tablero_Size + c];
    }

    void findVal(int v, int &r, int &c){
	for(int i{ 0 }; i < constantes::Tablero_Size; ++i){
	    for(int j{ 0 }; j < constantes::Tablero_Size; ++j){
		if(this->at(i, j) == v){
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

    int heuristic(Tablero &objective){
	int h{ 0 };
	
	for(int i{ 0 }; i < constantes::Tablero_Size; ++i){
	    for(int j{ 0 }; j < constantes::Tablero_Size; ++j){
		int currR, currC;
		
		int val{ objective.at(i, j) };
		
		if(val == 0) continue;
		
		findVal(val, currR, currC);

		h += manhattan(i, j, currR, currC);
		
	    }
	}

	return h;
    }
};

#endif
