#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#define MAX 15000

typedef int tVector[MAX];

void inicializarVector(tVector);

void generarAleatorios(tVector);

void ordenarDirectoBurbuja(tVector);
void ordenarDirectoSeleccion(tVector);
void ordenarDirectoInsercion(tVector);

void visualizarDatos(tVector);

int main()
{

    clock_t inicio, fin;
    double tiempoTotal;

    srand(time(NULL));

    tVector vector;

    generarAleatorios(vector);

    printf("\nLISTA SIN ORDENAR:\n");
    visualizarDatos(vector);

    inicio = clock();

    ordenarDirectoSeleccion(vector);

    fin = clock();

    tiempoTotal = ((double)(fin - inicio)) / CLOCKS_PER_SEC;

    printf("\nLISTA ORDENADA:\n");
    visualizarDatos(vector);

    printf("\nEl metodo se realizo en: %f segundos\n", tiempoTotal);

    return 0;
}

void generarAleatorios(tVector pVector)
{
    int i;

    for (i = 0; i < MAX; i++)
    {
        pVector[i] = rand() % 15000;
    }
}

void ordenarDirectoBurbuja(tVector pVector)
{
    int i, j;

    bool intercambiado;

    for (i = 0; i < MAX - 1; i++)
    {
        intercambiado = false;

        for (j = 0; j < MAX - i - 1; j++)
        {
            if (pVector[j] > pVector[j + 1])
            {
                int aux = pVector[j];
                pVector[j] = pVector[j + 1];
                pVector[j + 1] = aux;

                intercambiado = true;
            }
        }

        if (!intercambiado)
        {
            break;
        }
    }
}

void ordenarDirectoSeleccion(tVector pVector)
{
    int i, j, posMenor, valMenor;

    for (i = 0; i < MAX - 1; i++)
    {
        valMenor = pVector[i];
        posMenor = i;

        for (j = i + 1; j < MAX; j++)
        {
            if (pVector[j] < valMenor)
            {
                valMenor = pVector[j];
                posMenor = j;
            }
        }

        if (posMenor != i)
        {
            int aux = pVector[i];
            pVector[i] = pVector[posMenor];
            pVector[posMenor] = aux;
        }
    }
}

void ordenarDirectoInsercion(tVector pVector)
{
    int i, j, valActual;

    for (i = 1; i < MAX; i++)
    {
        valActual = pVector[i];

        j = i - 1;

        while ((j >= 0) && (pVector[j] > valActual))
        {
            pVector[j + 1] = pVector[j];
            j = j - 1;
        }

        pVector[j + 1] = valActual;
    }
}

void visualizarDatos(tVector pVector)
{
    int i;

    printf("\n");

    for (i = 0; i < MAX; i++)
    {
        printf("| %d ", pVector[i]);

        if (i == (MAX - 1))
        {
            printf("|");
        }
    }
}