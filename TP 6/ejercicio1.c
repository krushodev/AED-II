#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#define MAX 10

typedef float tVector[MAX];

void inicializarVector(tVector);

void ingresarDatos(tVector);

void ordenarDirectoBurbuja(tVector);
void ordenarDirectoSeleccion(tVector);
void ordenarDirectoInsercion(tVector);

void visualizarDatos(tVector);

int main()
{
    tVector vector;

    inicializarVector(vector);

    ingresarDatos(vector);

    printf("\nLISTA SIN ORDENAR:\n");

    visualizarDatos(vector);

    ordenarDirectoInsercion(vector);

    printf("\n\nLISTA ORDENADA:\n");

    visualizarDatos(vector);

    printf("\n\n");

    return 0;
}

void inicializarVector(tVector pVector)
{
    int i;

    for (i = 0; i < MAX; i++)
    {
        pVector[i] = 0.0;
    }
}

void ingresarDatos(tVector pVector)
{
    int i;

    for (i = 0; i < MAX; i++)
    {
        printf("\nPOS %d: ", i);
        scanf("%f", &pVector[i]);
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
                float aux = pVector[j];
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
    int i, j, posMenor;

    float valMenor;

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
            float aux = pVector[i];
            pVector[i] = pVector[posMenor];
            pVector[posMenor] = aux;
        }
    }
}

void ordenarDirectoInsercion(tVector pVector)
{
    int i, j;

    float valActual;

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
        printf("| %0.2f ", pVector[i]);

        if (i == (MAX - 1))
        {
            printf("|");
        }
    }
}