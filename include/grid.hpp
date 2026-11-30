#pragma once
#include "bloques.hpp"
#include <raylib.h>

class grid
{
private:
    bloques **celdas;
    int numRens;
    int numCols;
    int tamCelda;
    float originX;
    float originY;
    Rectangle CalcularRectCelda(int r, int c) const;
    bool IntentarMoverBloque(int r, int c);

public:
    grid();
    void Grid_Iniciar();
    void Grid_Borrar();
    void Grid_Dibujar();
    void Grid_Actualizar();
    void Grid_InicializarMatriz();
    void Gridxd(grid &g);
};
