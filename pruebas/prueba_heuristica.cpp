#include "../src/tablero.hpp"
#include <iostream>

int main()
{
    int num1[]{
	1, 2, 3,
	0, 4, 5,
	6, 7, 8
    };
    Tablero t1(num1);

    int num2[]{
	8, 2, 3,
	0, 4, 5,
	6, 7, 1
    };
    Tablero t2(num2);


    std::cout << "Posicion inicial: \n";
    t1.print();
    std::cout << "\n";

    std::cout << "Posición destino: \n";
    t2.print();
    std::cout << "\n";

    std::cout << "Heuristica(incial→destino): " << t1.heuristic(t2) << "\n";
}
