#pragma once
#include "bloques.hpp"
#include <raylib.h>
#include <vector>
#include "src\tablero.hpp"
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

public:
    grid();
    void Grid_Iniciar();
    void Grid_Borrar();
    void Grid_Dibujar();
    void Grid_Actualizar();
    void Grid_InicializarMatriz();
    bool IntentarMoverBloque(int r, int c);
    void Grid_CargarEstado(const std::vector<int> &estado);
    void Grid_SincronizarTablero(const Tablero &t);
    Tablero Grid_ObtenerTablero() const;
    void Gridxd(grid &g);
};
