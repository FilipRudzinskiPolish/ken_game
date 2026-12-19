#include "headers/text_outline.h"

void DrawOutlineText(const char *text, int x, int y, int fontsize, int thickness, Color text_colour, Color outline_color)
{
    for(int dx = -thickness; dx <= thickness; dx++)
    {
        for(int dy = -thickness; dy <= thickness; dy++)
        {
            if(dx*dx + dy*dy > thickness*thickness)
            {
                continue;
            }

            DrawText(text, x + dx, y + dy, fontsize, outline_color);
        }
    }

    DrawText(text, x, y, fontsize, text_colour);
}