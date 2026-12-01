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

    std::cout << "----------------------------------------------\n";
    std::cout << "PRUEBA_TABLERO_VALOR_DIRECTO\n";
    std::cout << "----------------------------------------------\n";
    int arr[] {
	2, 5, 4,
	6, 1, 3,
	0, 7, 8
    };
    int r, c;

    Tablero t2(arr);
    t2.print();
    std::cout << "\n";
    t2.getZero(r, c);
    std::cout << "El cero está en (" << r << ", " << c<< ")\n";

    t2.moveTo(2, 0, 1, 0);
    t2.print();

    t2.getZero(r, c);
    std::cout << "El cero está en (" << r << ", " << c<< ")\n";

    std::cout << "\n"
	      << "-----------------------------------------------\n"
	      << " PRUEBA VECINOS\n"
	      << "-----------------------------------------------\n";

    Tablero tVecinos(t2);
    std::cout << "Tablero \"Inicial\":\n";
    tVecinos.print();
    std::cout << "\n\nPosibles vecinos:\n";
    auto vecinos{ tVecinos.vecinos() };
    std::cout << "Hay " << vecinos.size() << " posibles vecinos!\n";
    for(auto &tab : vecinos){
	tab.print();
	std::cout << "\n\n";
    }
}
