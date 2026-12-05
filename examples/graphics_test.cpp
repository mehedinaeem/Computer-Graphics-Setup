#include <graphics.h>
#include <conio.h>

int main()
{
    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    line(100, 100, 300, 100);
    circle(200, 250, 80);
    rectangle(350, 150, 500, 300);

    getch();
    closegraph();

    return 0;
}
