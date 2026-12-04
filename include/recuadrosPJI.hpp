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
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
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
                char digito = static_cast<char>(key);
                bool yaPuestos = false;
                for (const recuadrosPJI &otra : grupo)
                {
                    if (&otra != this && !otra.getTexto().empty() && otra.getTexto()[0] == digito)
                    {
                        yaPuestos = true;
                        break;
                    }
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
        if (texto.empty())
        {
            return defecto;
        }
        try
        {
            return stoi(texto);
        }
        catch (const std::exception &e)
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
    Tablero actual = base;
    for (int i = 0; i < pasosMezcla; ++i)
    {
        std::vector<Tablero> opciones = actual.vecinos();
        if (!opciones.empty())
        {
            int idx = std::rand() % static_cast<int>(opciones.size());
            actual = opciones[idx];
        }
    }

    int k = 0;
    for (int r = 0; r < constantes::Tablero_Size; ++r)
    {
        for (int c = 0; c < constantes::Tablero_Size; ++c)
        {
            cajas[k++].setTexto(std::to_string(actual.pos(r, c)));
        }
    }
}