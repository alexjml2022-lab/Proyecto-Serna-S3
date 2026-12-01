#pragma once
#include <raylib.h>
constexpr int screenWidth = 800;
constexpr int screenHeight = 620;
// Botones-------------------------------------------------------------------------------

// Botones MENU---------------------------------------------------------------------------
Rectangle botonJugarM = {(float)(screenWidth / 2 - 125), 250, 250, 50};
Rectangle botonPreguntarJI = {(float)(screenWidth / 2 - 125), 350, 250, 50};

// Botones JuegoM-------------------------------------------------------------------------
Rectangle botonSugerir = {(float)((screenWidth / 2 + 30)), 500, 150, 30};

// Botones PreguntarJI---------------------------------------------------------------------
Rectangle botonJugarI = {(float)(screenWidth / 2 - 125), 550, 250, 50};

// Botones especial---------------------------------------------------------------------
Rectangle botonRegresar = {(float)((screenWidth / 2 - 200)), 500, 150, 30};
Rectangle botonSalir = {(float)(screenWidth / 2 - 125), 550, 250, 50};
