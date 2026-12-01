#pragma once
#include <raylib.h>
constexpr int screenWidth = 800;
constexpr int screenHeight = 620;
// Botones que aparecen en las pantallas------------------------------------------------------------------------------

// Botones MENU---------------------------------------------------------------------------
//Estado menu contiene Juego manual y pregunta Juego inteligente Inicio y asi 
Rectangle botonJugarM = {(float)(screenWidth / 2 - 125), 250, 250, 50};
Rectangle botonPreguntarJI_INI = {(float)(screenWidth / 2 - 125), 350, 250, 50};

// Botones JuegoM-------------------------------------------------------------------------
Rectangle botonSugerir = {(float)((screenWidth / 2 + 30)), 500, 150, 30};

// Botones PreguntarJI_INI---------------------------------------------------------------------
Rectangle botonPreguntarJI_META = {(float)(screenWidth / 2 - 125), 550, 250, 50};

// Botones PreguntarJI_META---------------------------------------------------------------------
Rectangle botonJugarI = {(float)(screenWidth / 2 - 125), 550, 250, 50};

// Botones especial---------------------------------------------------------------------
Rectangle botonRegresar = {(float)((screenWidth / 2 - 200)), 500, 150, 30};
Rectangle botonSalir = {(float)(screenWidth / 2 - 125), 550, 250, 50};
