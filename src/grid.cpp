#include "grid.hpp"
#include <iostream>
using namespace std;

void grid::Grid_Iniciar()
{
    this->numCols = 3;
    this->numRens = 3;
    this->tamCelda = 125;
    this->Grid_InicializarMatriz();
}

void grid::Grid_InicializarMatriz()
{
    this->Grid = new int *[this->numRens];
    for (size_t rengs = 0; rengs < this->numRens; rengs++)
    {
        this->Grid[rengs] = new int[this->numCols];
        for (size_t cols = 0; cols < this->numCols; cols++)
        {
            this->Grid[rengs][cols] = 0;
        }
    }
}

void grid::Grid_Borrar()
{
    if (this->Grid != nullptr)
    {
        for (size_t i = 0; i < this->numRens; i++)
        {
            delete[] this->Grid[i];
        }
        delete[] this->Grid;
        this->Grid = nullptr;
    }
}

void grid::Grid_Dibujar()
{
    for (size_t rengs = 0; rengs < this->numRens; rengs++)
    {
        for (size_t cols = 0; cols < this->numCols; cols++)
        {
            DrawRectangle(cols * this->tamCelda + 200, rengs * this->tamCelda + 100, this->tamCelda - .1, this->tamCelda - .1, BLACK);
        }
    }
}

void grid::Gridxd(grid &g)
{
    for (size_t rengs = 0; rengs < this->numRens; rengs++)
    {
        for (size_t cols = 0; cols < this->numCols; cols++)
        {
            DrawRectangle(cols * this->tamCelda + 200, rengs * this->tamCelda + 100, this->tamCelda - .1, this->tamCelda - .1, BLACK);
            
        }
    }
}