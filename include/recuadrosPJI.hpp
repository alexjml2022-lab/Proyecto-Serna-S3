#pragma once
#include <raylib.h>
#include <string>
#include <colors.hpp>
#include <vector>
using namespace std;
class recuadrosPJI
{
private:
    Rectangle caja;
    string texto;
    bool activa;
    int maxChars;

public:
    recuadrosPJI(Rectangle caja, int maxChars = 1, const string &inicial = "")
        : caja(caja), texto(inicial), activa(false), maxChars(maxChars) {};

    void actualizar(Vector2 raton, const vector<recuadrosPJI> &grupo)
    {
        //Actualiza de forma constante los nnumeros que reciben los recuadros INI y META
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            //Detecta el mouse
            activa = CheckCollisionPointRec(raton, caja);
        }
        if (!activa)
        {
            return;
        }
        int key = GetCharPressed();
        while (key > 0)
        {
            if (key >= '0' && key <= '8' && texto.size() < maxChars)
            {
                //Solo lee los numeros del 0 al 8
                char digito = static_cast<char>(key);
                bool yaPuestos = false;
                for (const recuadrosPJI &otra : grupo)
                {
                    if (&otra != this && !otra.getTexto().empty() && otra.getTexto()[0] == digito)
                    {
                        yaPuestos = true;
                        break;
                    }
                    //Realiza una comparacion entre los numeros ya puestos y los marca como verdaderos para que ya no se puedan asignar 
                }

                if (!yaPuestos)
                {
                    if (maxChars == 1)
                    {
                        texto = string(1, digito);
                    }
                    else if (static_cast<int>(texto.size()) < maxChars)
                    {
                        texto.push_back(digito);
                    }
                }
            }
            key = GetCharPressed();
        }
        if (IsKeyPressed(KEY_BACKSPACE) && !texto.empty())
        {
            texto.pop_back();
        }
    };

    void dibujar() const
    {
        Color fondo = activa ? WHITE : tetoGrey;
        Color borde = activa ? tetoRed : tetoDark;

        DrawRectangleRec(caja, fondo);
        DrawRectangleLinesEx(caja, 2.0f, borde);

        const char *str = texto.empty() ? "1" : texto.c_str();
        Color colorTexto = texto.empty() ? tetoGrey : tetoDark;
        DrawText(str, caja.x + 22, caja.y + 10, 24, colorTexto);
    };
    
    void actualizarTexto(Vector2 raton)
    {
        //Metodo parecido al de actualizar pero que sirve para los recuadors de los usuarios
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            activa = CheckCollisionPointRec(raton, caja);
        }
        if (!activa)
        {
            return;
        }

        if (IsKeyPressed(KEY_BACKSPACE) && !texto.empty())
        {
            texto.pop_back();
        }

        int key = GetCharPressed();
        while (key > 0)
        {
            if (key >= 32 && key <= 126 && static_cast<int>(texto.size()) < maxChars)
            {
                texto.push_back(static_cast<char>(key));
            }
            key = GetCharPressed();
        }
    }

    int AEntero(int defecto = 1) const
    {
        //Pone por default 1 al seleccionar un cuadro
        if (texto.empty())
        {
            return defecto;
        }
        try
        {
            return stoi(texto);
        }
        catch (const exception &e)
        {
            return defecto;
        }
    };

    void setTexto(const string &nuevoTexto)
    {
        texto = nuevoTexto;
        activa = false;
    };
    bool EstaActiva()
    {
        return activa;
    };

    void limpiar()
    {
        texto.clear();
        activa = false;
    };
    const string &getTexto() const
    {
        return texto;
    }
};

static void reiniciar_RecuadrosPJI(vector<recuadrosPJI> &ini, vector<recuadrosPJI> &meta)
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

static void llenar_AleatoriamentePJI(vector<recuadrosPJI> &cajas, const Tablero &base, int pasosMezcla = 30)
{
    //llena de forma aleatoriamente INI y META
    Tablero actual = base;
    for (int i = 0; i < pasosMezcla; ++i)
    {
        vector<Tablero> opciones = actual.vecinos();
        if (!opciones.empty())
        {
            int idx = rand() % static_cast<int>(opciones.size());
            actual = opciones[idx];
        }
        //LLena la matriz del 0 al 8 y para garantizar que no se repitan revisa uno por uno las posiciones de las fichas
        //con el numero random que se saco
    }

    int k = 0;
    for (int r = 0; r < constantes::Tablero_Size; ++r)
    {
        for (int c = 0; c < constantes::Tablero_Size; ++c)
        {
            cajas[k++].setTexto(to_string(actual.pos(r, c)));
        }
        //coloca todos los numeros ya puestos en el tablero para colocarlos en los recuadros INI y META
    }
}