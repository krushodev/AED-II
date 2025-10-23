#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 6

typedef int tVector[MAX];

typedef struct
{
    tVector caras;
    int actual;
} tDado;

void inicializar(tDado *pDado);
int lanzar(tDado *);
int actual(tDado *);

void inicializar(tDado *pDado)
{
    int i;

    for (i = 0; i < MAX; i++)
    {
        pDado->caras[i] = i + 1;
    }

    pDado->actual = -1;
}

int lanzar(tDado *pDado)
{
    srand(time(NULL));

    int random = rand() % MAX;

    int valor = pDado->caras[random];

    pDado->actual = valor;

    return valor;
}

int actual(tDado *pDado)
{
    return pDado->actual;
}