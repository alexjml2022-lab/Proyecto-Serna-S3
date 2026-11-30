#pragma once
#include <raylib.h>
class bloques
{
private:
    int id;
    int tam;
    int num;
    Rectangle rect;

public:
    bloques();
    bloques(int id, int tam, int num, Rectangle rect);
    void Dibujar();
    bool Seleccionado();
    int getNum() const { return num; };
    void setNum(int n) { num = n; };
    void setRect(Rectangle r) { rect = r; };

    ~bloques();
};