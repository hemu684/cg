#include <graphics.h>
#include <conio.h>
#include <stdio.h>


void boundaryFill8(int x, int y, int fillColor, int boundaryColor)
{
    int currentColor = getpixel(x, y);
    if (currentColor != boundaryColor && currentColor != fillColor)
    {
        putpixel(x, y, fillColor);

        
        boundaryFill8(x + 1, y, fillColor, boundaryColor);
        boundaryFill8(x - 1, y, fillColor, boundaryColor);
        boundaryFill8(x, y + 1, fillColor, boundaryColor);
        boundaryFill8(x, y - 1, fillColor, boundaryColor);
        boundaryFill8(x + 1, y + 1, fillColor, boundaryColor);
        boundaryFill8(x - 1, y - 1, fillColor, boundaryColor);
        boundaryFill8(x + 1, y - 1, fillColor, boundaryColor);
        boundaryFill8(x - 1, y + 1, fillColor, boundaryColor);
    }
}

int main()
{
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");


    rectangle(100, 100, 300, 300);

   
    circle(200, 200, 50);

    
    boundaryFill8(150, 150, GREEN, WHITE);

    boundaryFill8(200, 200, RED, WHITE);

    getch();
    closegraph();
    return 0;
}
