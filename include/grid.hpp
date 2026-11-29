#pragma once
#include <vector>
#include <raylib.h>

class grid
{
private:
    int **Grid;
    int numRens;
    int numCols;
    int tamCelda;

public:
    void Grid_Iniciar();
    void Grid_Borrar();
    void Grid_Dibujar();
    void Grid_InicializarMatriz();
    void Gridxd(grid &grid);
};
