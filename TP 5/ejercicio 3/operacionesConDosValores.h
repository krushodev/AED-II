#include <stdio.h>
#include <stdbool.h>

int mayor(int, int);

int menor(int, int);

bool iguales(int, int);

void intercambiar(int *, int *);

int mayor(int a, int b)
{
    return a > b ? a : b;
}

int menor(int a, int b)
{
    return a < b ? a : b;
}

bool iguales(int a, int b)
{
    return a == b;
}

void intercambiar(int *a, int *b)
{
    int aux = *a;

    *a = *b;

    *b = aux;
}
