#include <stdio.h>
#include "operacionesConDosValores.h"

int main()
{
    int a = 10, b = 20;

    printf("\nEl mayor es: %d", mayor(a, b));
    printf("\nEl menor es: %d", menor(a, b));
    printf("\n¿Son iguales?: %s", iguales(a, b) ? "Si" : "No");

    printf("\n A = %d | B = %d", a, b);

    printf("\nLuego de intercambiar...");

    intercambiar(&a, &b);

    printf("\n A = %d | B = %d\n", a, b);

    return 0;
}
