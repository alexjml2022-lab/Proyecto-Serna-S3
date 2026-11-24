#include "../src/tablero.hpp"
#include <iostream>

int main()
{
    Tablero t;
    t.print();
    std::cout << '\n';
    
    t.at(0, 1) = 2;
    t.print();
    std::cout << '\n';

    t.moveTo(0, 1, 1, 2);
    t.print();

    auto movPosibles{ t.possibleMoves(1, 2) };
    std::cout << "Movimientos posibles de 1,2\n";
    for(auto p : movPosibles){
	std::cout << MovementToString(p) << " ";
    }
    std::cout << '\n';
    std::cout << '\n';

    t.at(1, 1) = 6;
    t.print();

    std::cout << "Movimientos posibles de 1,2\n";
    movPosibles = t.possibleMoves(1, 2);
    for(auto p : movPosibles){
	std::cout << MovementToString(p) << " ";
    }

    std::cout << "\n";
    std::cout << "Esta vacío 1, 1? " << ((t.isEmpty(1, 1)) ? "SI" : "NO") << "\n";
}
