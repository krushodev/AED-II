#include <stdio.h>
#include <stdbool.h>
#define MAX 10

typedef int tVector[MAX];

void ingresarDatos(tVector);
void visualizarDatos(tVector);
/* bool existeValor(tVector, int); */
bool busquedaSecuencial(tVector, int);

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

/* bool existeValor(tVector pVector, int pValor)
{
    int i;
    bool existe = false;

    for (i = 0; i < MAX; i++)
    {
        if (pVector[i] == pValor)
        {
            existe = true;
            break;
        }
    }

    return existe;
}

 */

bool busquedaSecuencial(tVector pVector, int pValor)
{
    int i = 0;
    bool existe = false;

    while (!(pVector[i] == pValor) && i != MAX)
    {
        i++;
    }

    if (pVector[i] == pValor)
    {
        existe = true;
    }

    return existe;
}
