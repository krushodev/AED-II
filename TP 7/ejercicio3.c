#include <stdio.h>
#include <stdbool.h>
#define MAX 10000

typedef float tVector[MAX];

typedef struct
{
    int pos;
    int valor;
} tElementoVector;

void ingresarDatos(tVector);
void visualizarDatos(tVector);
tElementoVector mayorValor(tVector);
tElementoVector menorValor(tVector);
float semisuma(tVector);

int max;

int main()
{
    tVector vector;

    printf("\n Ingrese la cantidad maxima del arreglo: ");
    scanf("%d", &max);

    ingresarDatos(vector);

    return 0;
}

void ingresarDatos(tVector pVector)
{
    int i;

    for (i = 0; i < max; i++)
    {
        printf("\nPOS %d", i);
        scanf("%d", pVector[i]);
    }
}

void visualizarDatos(tVector pVector)
{
    int i;

    for (i = 0; i < MAX; i++)
    {
        printf("| %d ", pVector[i]);
        if (i == (MAX - 1))
        {
            printf("|");
        }
    }
}

tElementoVector mayorValor(tVector pVector)
{
    int i;
    tElementoVector elemento = {.pos = 0, .valor = pVector[0]};

    for (i = 0; i < max; i++)
    {
        if (pVector[i] > elemento.valor)
        {
            elemento.valor = pVector[i];
            elemento.pos = i;
        }
    }

    return elemento;
}

tElementoVector menorValor(tVector pVector)
{
    int i;
    tElementoVector elemento = {.pos = 0, .valor = pVector[0]};

    for (i = 0; i < max; i++)
    {
        if (pVector[i] < elemento.valor)
        {
            elemento.valor = pVector[i];
            elemento.pos = i;
        }
    }

    return elemento;
}

float semisuma(tVector pVector)
{
    tElementoVector elementoMayorValor = mayorValor(pVector);
    tElementoVector elementoMenorValor = mayorValor(pVector);

    return (float)(elementoMayorValor.valor + elementoMenorValor.valor) / 2;
}
