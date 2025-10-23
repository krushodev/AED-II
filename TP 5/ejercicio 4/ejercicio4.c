#include <stdio.h>
#include "dado.h"
#include <unistd.h>

tDado dado;

int main()
{
    inicializar(&dado);

    printf("\nLanzando...");
    usleep(500000);

    printf("\nEl dado está girando...");
    usleep(1000000);

    for (int i = 0; i < 3; i++)
    {
        printf(".");
        fflush(stdout);
        usleep(500000);
    }
    printf("\n\nEl dado ha caido el valor: %d\n", lanzar(&dado));

    printf("\nEl valor actual es: %d\n", actual(&dado));
    return 0;
}