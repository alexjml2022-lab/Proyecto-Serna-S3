#include <raylib.h>
#include "colors.hpp"
#include "dibujar_texto.hpp"
#include "botones.hpp"
#include "grid.hpp"
#include "recuadrosPJI.hpp"

enum estados
{
    MENU,
    JUEGOM,
    PREGUNTAJI,
    JUEGOI
};

static void reiniciar_cajas(vector<recuadrosPJI> &ini, vector<recuadrosPJI> &meta)
{
    for (recuadrosPJI &c : ini)
    {
        c.limpiar();
    }
    for (recuadrosPJI &c : meta)
    {
        c.limpiar();
    }
}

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

    vector<recuadrosPJI> recibir_INI;
    for (int i = 0; i < 9; i++)
    {
        Rectangle rec = {
            100.0f + (i % 3) * 80.0f,
            180.0f + (i / 3) * 70.0f,
            65.0f,
            45.0f};
        recibir_INI.emplace_back(rec, 1);
    }

    vector<recuadrosPJI> recibir_META;
    for (int i = 0; i < 9; i++)
    {
        Rectangle rec = {
            450.0f + (i % 3) * 80.0f,
            180.0f + (i / 3) * 70.0f,
            65.0f,
            45.0f};
        recibir_META.emplace_back(rec, 1);
    }
    vector<int> orden_INI;
    vector<int> orden_META;
    // Main game loop-----------------------------------------------------------------------
    estados estadoj = MENU;
    while (!WindowShouldClose()) // Detect window close button or ESC key
    {
        // Update
        //----------------------------------------------------------------------------------
        Vector2 raton_posicion = GetMousePosition();

        // MouseMenu----------------------------------------------------------
        bool ratonSobreBotonJugarM = CheckCollisionPointRec(raton_posicion, botonJugarM);
        bool ratonSobreBotonPreguntarJI_INI = CheckCollisionPointRec(raton_posicion, botonPreguntarJI_INI);

        // MouseJuegoManual----------------------------------------------------------
        bool ratonSobreBotonSugerir = CheckCollisionPointRec(raton_posicion, botonSugerir);

        // MouseJugarI---------------------------------------------------------------------
        bool ratonSobreBotonJugarI = CheckCollisionPointRec(raton_posicion, botonJugarI);

        // MouseRegresar------------------------------------------------------
        bool ratonSobreBotonRegresar = CheckCollisionPointRec(raton_posicion, botonRegresar);
        bool ratonSobreBotonSalir = CheckCollisionPointRec(raton_posicion, botonSalir);

        /*---------------------------LOGICA----------------------------------------------------------------------*/
        switch (estadoj)
        {
        case MENU:
            if (ratonSobreBotonJugarM && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                grid.Grid_Iniciar();
                estadoj = JUEGOM;
            }
            else if (ratonSobreBotonPreguntarJI_INI && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                reiniciar_cajas(recibir_INI, recibir_META);
                estadoj = PREGUNTAJI;
            }
            else if (ratonSobreBotonSalir && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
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
            break;

        case PREGUNTAJI:
            for (recuadrosPJI &recibe : recibir_INI)
            {
                recibe.actualizar(raton_posicion);
            }
            for (recuadrosPJI &recibe : recibir_META)
            {
                recibe.actualizar(raton_posicion);
            }

            if (ratonSobreBotonRegresar && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                reiniciar_cajas(recibir_INI, recibir_META);
                estadoj = MENU;
            }
            else if (ratonSobreBotonJugarI && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                orden_INI.clear();
                orden_INI.reserve(recibir_INI.size());
                for (recuadrosPJI &recibe : recibir_INI)
                {
                    orden_INI.push_back(recibe.AEntero(0));
                }

                orden_META.clear();
                orden_META.reserve(recibir_META.size());
                for (recuadrosPJI &recibe : recibir_META)
                {
                    orden_META.push_back(recibe.AEntero(0));
                }
                estadoj = JUEGOI;
            }
            break;

        case JUEGOI:
            if (ratonSobreBotonRegresar && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                reiniciar_cajas(recibir_INI, recibir_META);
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
            else if (ratonSobreBotonPreguntarJI_INI)
            {
                DrawRectangleRoundedLines(botonPreguntarJI_INI, 0.3f, 6, WHITE);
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
        else if (estadoj == PREGUNTAJI)
        {
            if (ratonSobreBotonJugarI)
            {
                DrawRectangleRoundedLines(botonJugarI, 0.3f, 6, WHITE);
            }
            if (ratonSobreBotonRegresar)
            {
                DrawRectangleRoundedLines(botonRegresar, 0.3f, 6, WHITE);
            }
        }
        else if (estadoj == JUEGOI)
        {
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

            // Botones de Juego Inteligente(estado que preguinta)------------------------------------------------------------------------
            DrawRectangleRounded(botonPreguntarJI_INI, 0.3f, 6, ratonSobreBotonPreguntarJI_INI ? LIGHTGRAY : tetoRed);
            Button_DrawTextCentered("Juego Inteligente", botonPreguntarJI_INI, 28, WHITE);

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

        case PREGUNTAJI:
            DrawText("Estado Inicial", 125, 135, 24, BLACK);
            for (recuadrosPJI &recibe : recibir_INI)
            {
                recibe.dibujar();
            }

            DrawText("Estado Meta", 485, 135, 24, BLACK);
            for (recuadrosPJI &recibe : recibir_META)
            {
                recibe.dibujar();
            }

            DrawRectangleRounded(botonJugarI, 0.3f, 6, ratonSobreBotonJugarI ? LIGHTGRAY : tetoRed);
            Button_DrawTextCentered("Iniciar", botonJugarI, 28, WHITE);

            // Boton Regresar-----------------------------------------------------------------------------
            DrawRectangleRounded(botonRegresar, 0.3f, 6, ratonSobreBotonRegresar ? LIGHTGRAY : tetoRed);
            Button_DrawTextCentered("Regresar", botonRegresar, 20, WHITE);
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