#include <raylib.h>
#include "colors.hpp"
#include "dibujar_texto.hpp"
#include "botones.hpp"
#include "grid.hpp"
enum estados
{
    MENU,
    JUEGOM,
    JUEGOI
};
//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------

    InitWindow(screenWidth, screenHeight, "8-PUZZLE");

    SetTargetFPS(60); // SeBBt our game to run at 60 frames-per-second
    //---------------------------------------------------------------------------------------
    // Deteccion de botones-------------------------------------------------------------------
    //  Mouse------------------------

    grid grid;
    grid.Grid_Iniciar();
    // Main game loop-----------------------------------------------------------------------
    estados estadoj = MENU;
    while (!WindowShouldClose()) // Detect window close button or ESC key
    {
        // Update
        //----------------------------------------------------------------------------------
        Vector2 raton_posicion = GetMousePosition();

        // MouseMenu----------------------------------------------------------
        bool ratonSobreBotonJugarM = CheckCollisionPointRec(raton_posicion, botonJugarM);
        bool ratonSobreBotonJugarI = CheckCollisionPointRec(raton_posicion, botonJugarI);

        // MouseJuegoManual----------------------------------------------------------
        bool ratonSobreBotonSugerir = CheckCollisionPointRec(raton_posicion, botonSugerir);

        // MouseRegresar------------------------------------------------------
        bool ratonSobreBotonRegresar = CheckCollisionPointRec(raton_posicion, botonRegresar);
        bool ratonSobreBotonSalir = CheckCollisionPointRec(raton_posicion, botonSalir);
        switch (estadoj)
        {
        case MENU:
            if (ratonSobreBotonJugarM && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                grid.Grid_Iniciar();
                estadoj = JUEGOM;
            }
            else if (ratonSobreBotonJugarI && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                estadoj = JUEGOI;
            }
            if (ratonSobreBotonSalir && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                CloseWindow();
                return 0;
            }
            break;
        case JUEGOM:
            if (ratonSobreBotonRegresar && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                estadoj = MENU;
            }

        case JUEGOI:
            if (ratonSobreBotonRegresar && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                estadoj = MENU;
            }
            break;

        default:
            break;
        }
        //----------------------------------------------------------------------------------

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

        ClearBackground(RAYWHITE);
        // Decoracion de botones-------------------------------------------------------------

        if (estadoj == MENU)
        {
            if (ratonSobreBotonJugarM)
            {
                DrawRectangleRoundedLines(botonJugarM, 0.3f, 6, WHITE);
            }
            else if (ratonSobreBotonJugarI)
            {
                DrawRectangleRoundedLines(botonJugarI, 0.3f, 6, WHITE);
            }
            else if (ratonSobreBotonRegresar)
            {
                DrawRectangleRoundedLines(botonRegresar, 0.3f, 6, WHITE);
            }
            else if (ratonSobreBotonSalir)
            {
                DrawRectangleRoundedLines(botonSalir, 0.3f, 6, WHITE);
            }
        }
        else if (estadoj == JUEGOM)
        {
            if (ratonSobreBotonSugerir)
            {
                DrawRectangleRoundedLines(botonSugerir, 0.3f, 6, WHITE);
            }
            if (ratonSobreBotonRegresar)
            {
                DrawRectangleRoundedLines(botonRegresar, 0.3f, 6, WHITE);
            }
        }

        // Dibujos---------------------------------------------------------------------------------
        switch (estadoj)
        {
        case MENU:
            // tituilo----------------------------------------------------------------------------------
            Text_DrawTitleCentered("8-puzzle", 100, 50, BLACK);

            // Botones de Juego Manual------------------------------------------------------------------------
            DrawRectangleRounded(botonJugarM, 0.3f, 6, ratonSobreBotonJugarM ? LIGHTGRAY : tetoRed);
            Button_DrawTextCentered("Juego Manual", botonJugarM, 28, WHITE);

            // Botones de Juego Inteligente------------------------------------------------------------------------
            DrawRectangleRounded(botonJugarI, 0.3f, 6, ratonSobreBotonJugarI ? LIGHTGRAY : tetoRed);
            Button_DrawTextCentered("Juego Inteligente", botonJugarI, 28, WHITE);

            // Boton salir-----------------------------------------------------------------------------
            DrawRectangleRounded(botonSalir, 0.3f, 6, ratonSobreBotonSalir ? LIGHTGRAY : tetoRed);
            Button_DrawTextCentered("Salir", botonSalir, 28, WHITE);
            break;

        case JUEGOM:
            grid.Grid_Actualizar();
            grid.Grid_Dibujar();
            // Boton Regresar-----------------------------------------------------------------------------
            DrawRectangleRounded(botonRegresar, 0.3f, 6, ratonSobreBotonRegresar ? LIGHTGRAY : tetoRed);
            Button_DrawTextCentered("Regresar", botonRegresar, 20, WHITE);

            // Boton sugerir
            DrawRectangleRounded(botonSugerir, 0.3f, 6, ratonSobreBotonSugerir ? LIGHTGRAY : tetoRed);
            Button_DrawTextCentered("Sugerir", botonSugerir, 20, WHITE);
            break;

        case JUEGOI:
            grid.Grid_Actualizar();
            grid.Grid_Dibujar();
            // Boton Regresar-----------------------------------------------------------------------------
            DrawRectangleRounded(botonRegresar, 0.3f, 6, ratonSobreBotonRegresar ? LIGHTGRAY : tetoRed);
            Button_DrawTextCentered("Regresar", botonRegresar, 20, WHITE);
            break;
        default:
            break;
        }
        // fin del dibujo------------------------------------------------------------------------------
        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    grid.Grid_Borrar();
    CloseWindow(); // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}