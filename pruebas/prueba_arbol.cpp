#include "../src/game_tree.hpp"
#include <bits/stdc++.h>

int main()
{
    int inicio[9];
    std::cout << "Ingrese la posición inicial:\n";
    for(int i{ 0 }; i < 9; ++i){
	std::cin >> inicio[i];
    }

    
    int fin[9];
    std::cout << "Ingrese la posición final:\n";
    for(int i{ 0 }; i < 9; ++i){
	std::cin >> fin[i];
    }

    Tablero tInicio(inicio);
    Tablero tFin(fin);

    std::vector<Tablero> camino{ Arbol_conseguir(tInicio, tFin) };

    if(camino.empty()){
	std::cout << "Buena suerte, es imposible :)\n";
    } else{
	std::cout << "la ruta es la siguiente:\n\n";

	for(std::size_t i{ 0 }; i < camino.size(); ++i){
	    std::cout << "\n\nPOSICIÓN #" << i << "\n";
	    camino[i].print();
	}

	std::cout << "Resuelto en " << camino.size() - 1 << " movimientos >:D\n";
    }
};
