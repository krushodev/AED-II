#include <stdio.h>
#include <stdbool.h>
#define MAX 10

typedef float tVector[MAX];

void ingresarDatos(tVector);
void visualizarDatos(tVector);
bool busquedaBinaria(tVector, float);

int main()
{
    return 0;
}

void ingresarDatos(tVector pVector)
{
    int i;

    for (i = 0; i < MAX; i++)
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

bool busquedaBinaria(tVector pVector, float pValor)
{
    int extInf = 0;
    int extSup = MAX;
    int posMedio = -1;
    bool encontrado = false;

    while (!encontrado && extSup >= extInf)
    {
        posMedio = (extSup + extInf) / 2;

        if (pValor == pVector[posMedio])
        {
            encontrado = true;
        }
        else
        {
            if (pValor > pVector[posMedio])
            {
                extInf = posMedio + 1;
            }
            else
            {
                extSup = posMedio - 1;
            }
        }
    }

    return encontrado;
}