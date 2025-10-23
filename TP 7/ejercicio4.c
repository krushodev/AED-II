#include <stdio.h>
#include <stdbool.h>
#define MAX_FILAS 5
#define MAX_COLUMNAS 4

typedef int tMatriz[MAX_FILAS][MAX_COLUMNAS];

typedef struct
{
    int fila;
    int columna;

} tPosMatriz;

typedef struct
{
    tPosMatriz pos;
    int valor;
} tElementoMatriz;

void ingresarDatos(tMatriz);
void visualizarDatos(tMatriz);

tElementoMatriz mayorValor(tMatriz);
tElementoMatriz menorValor(tMatriz);

int main()
{
    return 0;
}

void ingresarDatos(tMatriz pMatriz)
{
    int i, j;

    for (i = 0; i < MAX_FILAS; i++)
    {
        for (j = 0; j < MAX_COLUMNAS; j++)
        {
            printf("\nFILA %d - COLUMNA:  %d", i, j);
            scanf("%d", pMatriz[i][j]);
        }
    }
}

void visualizarDatos(tMatriz pMatriz)
{
    int i, j;

    for (i = 0; i < MAX_FILAS; i++)
    {
        printf("\n");
        for (j = 0; j < MAX_COLUMNAS; j++)
        {
            printf("| %d ", pMatriz[i][j]);
            if (i == (MAX_COLUMNAS - 1))
            {
                printf("|");
            }
        }
    }
}

tElementoMatriz mayorValor(tMatriz pMatriz)
{
    int i, j;
    tElementoMatriz elemento = {.pos = {.fila = 0, .columna = 0}, .valor = pMatriz[0][0]};

    for (i = 0; i < MAX_FILAS; i++)
    {
        for (j = 0; j < MAX_COLUMNAS; j++)
        {
            if (pMatriz[i][j] > elemento.valor)
            {
                elemento.valor = pMatriz[i][j];
                elemento.pos.fila = i;
                elemento.pos.columna = j;
            }
        }
    }

    return elemento;
}

tElementoMatriz menorValor(tMatriz pMatriz)
{
    int i, j;
    tElementoMatriz elemento = {.pos = {.fila = 0, .columna = 0}, .valor = pMatriz[0][0]};

    for (i = 0; i < MAX_FILAS; i++)
    {
        for (j = 0; j < MAX_COLUMNAS; j++)
        {
            if (pMatriz[i][j] < elemento.valor)
            {
                elemento.valor = pMatriz[i][j];
                elemento.pos.fila = i;
                elemento.pos.columna = j;
            }
        }
    }

    return elemento;
}