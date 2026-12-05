#include "../include/dibujar_texto.hpp"
//dibuja texto centrado en los botones
void Button_DrawTextCentered(const char *text, Rectangle btn, int fontSize, Color color)
{
    int textWidth = MeasureText(text, fontSize);
    int textX = btn.x + (btn.width - textWidth) / 2;
    int textY = btn.y + (btn.height - fontSize) / 2;
    DrawText(text, textX, textY, fontSize, color);
}
//dibuja texto centrado en la pantalla
void Text_DrawTitleCentered(const char *text, int y, int fontSize, Color color)
{
    int textWidth = MeasureText(text, fontSize);
    int textX = ((textWidth) / 2)+170;
    DrawText(text, textX, y, fontSize, color);
}