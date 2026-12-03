#include <raylib.h>
#include "colors.hpp"
#include "dibujar_texto.hpp"
#include "botones.hpp"
#include "grid.hpp"
#include "recuadrosPJI.hpp"
#include "tablero.hpp"
#include "game_tree.hpp"
#include <cstdlib>
#include <ctime>

enum estados
{
    MENU,
    JUEGOM,
    PREGUNTAJI,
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
    //  Inicializar cosas------------------------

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
    vector<Tablero> rutaIA;
    size_t pasoActual = 0;
    bool sinSolucion = false;
    int metaManualArr[constantes::Tablero_Full_Size] = {1, 2, 3, 4, 5, 6, 7, 8, 0};
    Tablero tableroMetaManual(metaManualArr);
    string mensajeSugerencia = "";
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
        bool ratonSobreBotonAleatorioINI = CheckCollisionPointRec(raton_posicion, botonAleatorioINI);
        bool ratonSobreBotonAleatorioMETA = CheckCollisionPointRec(raton_posicion, botonAleatorioMETA);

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
                grid.Grid_CargarEstado(Tablero_Random(tableroMetaManual, 35));
                mensajeSugerencia.clear();
                estadoj = JUEGOM;
            }
            else if (ratonSobreBotonPreguntarJI_INI && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                reiniciar_RecuadrosPJI(recibir_INI, recibir_META);
                sinSolucion = false;
                estadoj = PREGUNTAJI;
            }
            else if (ratonSobreBotonSalir && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                CloseWindow();
                return 0;
            }
            break;

        case JUEGOM:
            if (ratonSobreBotonSugerir && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                Tablero estadoActual = grid.Grid_ObtenerTablero();
                if (estadoActual == tableroMetaManual)
                {
                    mensajeSugerencia = "Ya resolviste el tablero";
                }
                else
                {
                    vector<Tablero> rutaSug = Arbol_conseguir(estadoActual, tableroMetaManual);
                    if (rutaSug.size() > 1)
                    {
                        int br = -1, bc = -1;
                        estadoActual.getZero(br, bc);
                        int fichaSugerida = rutaSug[1].pos(br, bc);

                        mensajeSugerencia = "Sugerencia: mueve el bloque " + to_string(fichaSugerida);
                        grid.Grid_CargarEstado(conv_Tab_Vec(rutaSug[1]));
                    }
                    else
                    {
                        mensajeSugerencia = "No hay sugerencia disponible";
                    }
                }
            }
            if (ratonSobreBotonRegresar && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                mensajeSugerencia.clear();
                estadoj = MENU;
            }
            break;

        case PREGUNTAJI:
            for (recuadrosPJI &recibe : recibir_INI)
            {
                recibe.actualizar(raton_posicion, recibir_INI);
            }
            for (recuadrosPJI &recibe : recibir_META)
            {
                recibe.actualizar(raton_posicion, recibir_META);
            }

            if (ratonSobreBotonRegresar && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                reiniciar_RecuadrosPJI(recibir_INI, recibir_META);
                sinSolucion = false;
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

                int arrIni[constantes::Tablero_Full_Size]{};
                int arrMeta[constantes::Tablero_Full_Size]{};
                for (int i = 0; i < constantes::Tablero_Full_Size; ++i)
                {
                    arrIni[i] = (i < static_cast<int>(orden_INI.size())) ? orden_INI[i] : 0;
                    arrMeta[i] = (i < static_cast<int>(orden_META.size())) ? orden_META[i] : 0;
                }
                Tablero tInicio(arrIni);
                Tablero tFin(arrMeta);
                rutaIA = Arbol_conseguir(tInicio, tFin);
                pasoActual = 0;

                if (!rutaIA.empty())
                {
                    sinSolucion = false;
                    grid.Grid_CargarEstado(conv_Tab_Vec(rutaIA[0]));
                    estadoj = JUEGOI;
                }
                else
                {
                    sinSolucion = true;
                }
            }
            if (ratonSobreBotonAleatorioINI && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                int baseArr[constantes::Tablero_Full_Size] = {1, 2, 3, 4, 5, 6, 7, 8, 0};
                llenar_AleatoriamentePJI(recibir_INI, Tablero(baseArr), 30);
                sinSolucion = false;
            }
            else if (ratonSobreBotonAleatorioMETA && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                int baseArr[constantes::Tablero_Full_Size] = {1, 2, 3, 4, 5, 6, 7, 8, 0};
                llenar_AleatoriamentePJI(recibir_META, Tablero(baseArr), 30);
                sinSolucion = false;
            }
            break;

        case JUEGOI:
            if (!rutaIA.empty())
            {
                if ((ratonSobreBotonSugerir&&IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) && pasoActual + 1 < rutaIA.size())
                {
                    ++pasoActual;
                    grid.Grid_CargarEstado(conv_Tab_Vec(rutaIA[pasoActual]));
                }
                else if (IsKeyPressed(KEY_LEFT) && pasoActual > 0)
                {
                    --pasoActual;
                    grid.Grid_CargarEstado(conv_Tab_Vec(rutaIA[pasoActual]));
                }
            }

            if (ratonSobreBotonRegresar && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                reiniciar_RecuadrosPJI(recibir_INI, recibir_META);
                rutaIA.clear();
                pasoActual = 0;
                sinSolucion = false;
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
            if (ratonSobreBotonAleatorioINI)
            {
                DrawRectangleRoundedLines(botonAleatorioINI, 0.3f, 6, WHITE);
            }
            if (ratonSobreBotonAleatorioMETA)
            {
                DrawRectangleRoundedLines(botonAleatorioMETA, 0.3f, 6, WHITE);
            }
        }
        else if (estadoj == JUEGOI)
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
            if (!mensajeSugerencia.empty())
            {
                DrawText(mensajeSugerencia.c_str(), 270, 475, 22, BLACK);
            }
            // Boton Regresar-----------------------------------------------------------------------------
            DrawRectangleRounded(botonRegresar, 0.3f, 6, ratonSobreBotonRegresar ? LIGHTGRAY : tetoRed);
            Button_DrawTextCentered("Regresar", botonRegresar, 20, WHITE);

            // Boton sugerir
            DrawRectangleRounded(botonSugerir, 0.3f, 6, ratonSobreBotonSugerir ? LIGHTGRAY : tetoRed);
            Button_DrawTextCentered("Sugerir", botonSugerir, 20, WHITE);
            break;

        case PREGUNTAJI:
            if (sinSolucion)
            {
                Text_DrawTitleCentered("Sin solucion", 50, 20, tetoRed);
            }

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
            DrawRectangleRounded(botonAleatorioINI, 0.3f, 6, ratonSobreBotonAleatorioINI ? LIGHTGRAY : tetoRed);
            Button_DrawTextCentered("Aleatorio", botonAleatorioINI, 20, WHITE);

            DrawRectangleRounded(botonAleatorioMETA, 0.3f, 6, ratonSobreBotonAleatorioMETA ? LIGHTGRAY : tetoRed);
            Button_DrawTextCentered("Aleatorio", botonAleatorioMETA, 20, WHITE);
            DrawRectangleRounded(botonJugarI, 0.3f, 6, ratonSobreBotonJugarI ? LIGHTGRAY : tetoRed);
            Button_DrawTextCentered("Iniciar", botonJugarI, 28, WHITE);

            // Boton Regresar-----------------------------------------------------------------------------
            DrawRectangleRounded(botonRegresar, 0.3f, 6, ratonSobreBotonRegresar ? LIGHTGRAY : tetoRed);
            Button_DrawTextCentered("Regresar", botonRegresar, 20, WHITE);
            break;

        case JUEGOI:
            grid.Grid_Dibujar();
            // Boton sugerir
            DrawRectangleRounded(botonSugerir, 0.3f, 6, ratonSobreBotonSugerir ? LIGHTGRAY : tetoRed);
            Button_DrawTextCentered("Sugerir", botonSugerir, 20, WHITE);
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