#include "bloques.hpp"
#include <cstdio>

bloques::bloques() : id(0), tam(0), num(0), rect{0, 0, 0, 0} {};

bloques::bloques(int id, int tam, int num, Rectangle rect) : id(id), tam(tam), num(num), rect(rect) {};

bloques::~bloques() {};
//dibuja una ficho o un espacio vacio
void bloques::Dibujar()
{
    if (num == 0)
    {
        DrawRectangleRec(rect, DARKGRAY);
        return;
    }

    bool hover = CheckCollisionPointRec(GetMousePosition(), rect);
    Color colorFicha = hover ? SKYBLUE : RAYWHITE;

    DrawRectangleRec(rect, colorFicha);
    DrawRectangleLinesEx(rect, 2.0f, BLACK);

    char texto[4];
    snprintf(texto, sizeof(texto), "%d", num);
    int fontSize = 36;
    int textWidth = MeasureText(texto, fontSize);

    DrawText(
        texto,
        (int)(rect.x + (rect.width - textWidth) / 2.0f),
        (int)(rect.y + (rect.height - fontSize) / 2.0f),
        fontSize,
        BLACK);
}

//cabia de color si esta seleccionado
bool bloques::Seleccionado()
{
    return (num != 0) &&
           CheckCollisionPointRec(GetMousePosition(), rect) &&
           IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
}