#include "grid.hpp"
#include <iostream>
using namespace std;

grid::grid() : celdas(nullptr), numRens(3), numCols(3), tamCelda(125), originX(200.0f), originY(100.0f) {}

Rectangle grid::CalcularRectCelda(int r, int c) const
{
    float gap = 4.0f;
    return Rectangle{
        originX + c * tamCelda + gap,
        originY + r * tamCelda + gap,
        tamCelda - gap * 2.0f,
        tamCelda - gap * 2.0f};
        //calcula la poscion de cada ficha/espacio
}
void grid::Grid_Iniciar()
{
    this->numCols = 3;
    this->numRens = 3;
    this->tamCelda = 125;
    this->originX = 200.0f;
    this->originY = 100.0f;
    this->Grid_InicializarMatriz();
}

void grid::Grid_InicializarMatriz()
{
    Grid_Borrar();
    /* Pa' que jale */
    int inicial[3][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 0}};

    this->celdas = new bloques *[this->numRens];
    int idContador = 0;

    for (int r = 0; r < this->numRens; r++)
    {
        this->celdas[r] = new bloques[this->numCols];
        for (int c = 0; c < this->numCols; c++)
        {
            Rectangle rect = CalcularRectCelda(r, c);
            this->celdas[r][c] = bloques(idContador++, this->tamCelda, inicial[r][c], rect);
        }
    }
    //Inicia los espacios al crear bloques
}

void grid::Grid_Borrar()
{
    if (this->celdas != nullptr)
    {
        for (size_t i = 0; i < this->numRens; i++)
        {
            delete[] this->celdas[i];
        }
        delete[] this->celdas;
        this->celdas = nullptr;
    }
}

bool grid::IntentarMoverBloque(int r, int c)
{
    if (this->celdas == nullptr)
        return false;
    if (this->celdas[r][c].getNum() == 0)
        return false;

    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};

    for (int i = 0; i < 4; i++)
    {
        int nr = r + dr[i];
        int nc = c + dc[i];

        if (nr >= 0 && nr < this->numRens && nc >= 0 && nc < this->numCols)
        {
            if (this->celdas[nr][nc].getNum() == 0)
            {
                int valorbloIntentarMoverBloque = this->celdas[r][c].getNum();
                this->celdas[nr][nc].setNum(valorbloIntentarMoverBloque);
                this->celdas[r][c].setNum(0);
                return true;
            }
        }
    }
    return false;
}

void grid::Grid_Actualizar()
{
    if (this->celdas == nullptr)
        return;

    for (int r = 0; r < this->numRens; r++)
    {
        for (int c = 0; c < this->numCols; c++)
        {
            this->celdas[r][c].setRect(CalcularRectCelda(r, c));

            if (this->celdas[r][c].Seleccionado())
            {
                if (IntentarMoverBloque(r, c))
                {
                    return;
                }
            }
        }
    }
}

void grid::Grid_Dibujar()
{
    if (this->celdas == nullptr)
        return;

    for (int r = 0; r < this->numRens; r++)
    {
        for (int c = 0; c < this->numCols; c++)
        {
            this->celdas[r][c].Dibujar();
        }
    }
}
void grid::Grid_SincronizarTablero(const Tablero &t)
{
    if (this->celdas == nullptr)
        return;

    for (int r = 0; r < this->numRens; r++)
    {
        for (int c = 0; c < this->numCols; c++)
        {
            this->celdas[r][c].setNum(t.pos(r, c));
        }
    }
}

void grid::Grid_CargarEstado(const std::vector<int> &estado)
{
    Grid_Borrar();
    this->celdas = new bloques *[this->numRens];
    int idContador = 0;

    for (int r = 0; r < this->numRens; r++)
    {
        this->celdas[r] = new bloques[this->numCols];
        for (int c = 0; c < this->numCols; c++)
        {
            int idx = r * this->numCols + c;
            int val = (idx < static_cast<int>(estado.size())) ? estado[idx] : 0;
            Rectangle rect = CalcularRectCelda(r, c);
            this->celdas[r][c] = bloques(idContador++, this->tamCelda, val, rect);
        }
    }
}
Tablero grid::Grid_ObtenerTablero() const
{
    int arr[constantes::Tablero_Full_Size]{};
    for (int r = 0; r < this->numRens; r++)
    {
        for (int c = 0; c < this->numCols; c++)
        {
            int val = (this->celdas != nullptr) ? this->celdas[r][c].getNum() : 0;
            arr[r * this->numCols + c] = val;
        }
    }
    return Tablero(arr);
}
void grid::Gridxd(grid &g)
{
    g.Grid_Dibujar();
}