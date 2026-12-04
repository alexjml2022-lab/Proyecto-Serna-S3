#pragma once
#include <raylib.h>
constexpr int screenWidth = 800;
constexpr int screenHeight = 620;
// Botones que aparecen en las pantallas------------------------------------------------------------------------------

// Botones MENU---------------------------------------------------------------------------
// Estado menu contiene Juego manual y pregunta Juego inteligente Inicio y asi
Rectangle botonJugarM = {(float)(screenWidth / 2 - 125), 250, 250, 50};
Rectangle botonPreguntarJI_INI = {(float)(screenWidth / 2 - 125), 350, 250, 50};
Rectangle botonPuntajes = {(float)(screenWidth / 2 - 125), 450, 250, 50};

// Botones JuegoM-------------------------------------------------------------------------
//:<

// Botones PreguntarJI_INI---------------------------------------------------------------------
Rectangle botonAleatorioINI = {125.0f, 385.0f, 175.0f, 35.0f};
Rectangle botonAleatorioMETA = {475.0f, 385.0f, 175.0f, 35.0f};
Rectangle botonJugarI = {(float)(screenWidth / 2 - 125), 550, 250, 50};

// Boton en pantalla GANASTE------------------------------------------------------------
Rectangle botonGuardar = {(float)(screenWidth / 2 - 125), 420, 250, 45};
Rectangle cajaUserRect = {(float)(screenWidth / 2 - 150), 270.0f, 300.0f, 45.0f};

// Botones especial---------------------------------------------------------------------
Rectangle botonRegresar = {(float)((screenWidth / 2 - 200)), 500, 150, 30};
Rectangle botonSalir = {(float)(screenWidth / 2 - 125), 550, 250, 50};
Rectangle botonSugerir = {(float)((screenWidth / 2 + 30)), 500, 150, 30};