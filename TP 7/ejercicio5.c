#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#include <stdlib.h>

#define MAX_FILAS 10
#define MAX_COLUMNAS 7

typedef float tMatriz[MAX_FILAS][MAX_COLUMNAS];
typedef float tVector[MAX_FILAS];

typedef struct
{
    int fila;
    int columna;

} tPosMatriz;

typedef struct
{
    tPosMatriz pos;
    float valor;
} tElementoMatriz;

typedef struct
{
    int pos;
    float valor;
} tElementoVector;

void generarAleatorios(tMatriz);
void visualizarPuntajes(tMatriz);
void visualizarPuntajesFinal(tVector);
void obtenerPuntuacionFinal(tMatriz, tVector);
tElementoMatriz mayorValor(tMatriz);
tElementoMatriz menorValor(tMatriz);

int main()
{
    tMatriz puntuaciones;
    tVector puntuacionesFinales;

    srand(time(NULL));

    generarAleatorios(puntuaciones);

    visualizarPuntajes(puntuaciones);

    obtenerPuntuacionFinal(puntuaciones, puntuacionesFinales);

    visualizarPuntajesFinal(puntuacionesFinales);

    return 0;
}

void generarAleatorios(tMatriz pMatriz)
{
    int i, j;

    for (i = 0; i < MAX_FILAS; i++)
    {
        for (j = 0; j < MAX_COLUMNAS; j++)
        {
            pMatriz[i][j] = (rand() % 10) * 0.25;
        }
    }
}

void visualizarPuntajes(tMatriz pMatriz)
{
    int i, j;

    for (i = 0; i < MAX_FILAS; i++)
    {
        printf("\n\n");
        for (j = 0; j < MAX_COLUMNAS; j++)
        {
            printf("\t%0.1f\t", pMatriz[i][j]);
        }
    }

    printf("\n");
}

void visualizarPuntajesFinal(tVector pVector)
{
    int i;
    tElementoVector ganador = {.pos = 0, .valor = pVector[0]};

    for (i = 0; i < MAX_FILAS; i++)
    {
        if (pVector[i] > ganador.valor)
        {
            ganador.pos = i;
            ganador.valor = pVector[i];
        }

        printf("\nEl participante N°%d tiene un total de %0.1f puntos", i + 1, pVector[i]);
    }

    printf("\n\nEl ganador es el particiapante N°%d, con %0.1f puntos totales\n", ganador.pos + 1, ganador.valor);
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

void obtenerPuntuacionFinal(tMatriz pMatriz, tVector pVector)
{
    int i, j;

    float total;

    tElementoMatriz mayor = mayorValor(pMatriz);
    tElementoMatriz menor = menorValor(pMatriz);

    bool esMayorValor = (mayor.pos.fila == i && mayor.pos.columna == j) && mayor.valor == pMatriz[i][j];
    bool esMenorValor = (menor.pos.fila == i && menor.pos.columna == j) && menor.valor == pMatriz[i][j];

    for (i = 0; i < MAX_FILAS; i++)
    {
        total = 0;

        for (j = 0; j < MAX_COLUMNAS; j++)
        {
            if (!(esMenorValor || esMayorValor))
            {
                total += pMatriz[i][j];
            }
        }

        pVector[i] = total;
    }
}