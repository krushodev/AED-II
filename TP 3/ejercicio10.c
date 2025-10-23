#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

typedef char tString[35];

void ingresarDatos();
bool esPalindroma(tString, int, int);

tString palabra;

int main()
{
    ingresarDatos();

    int longitudPalabra = strlen(palabra);

    bool resultado = esPalindroma(palabra, 0, longitudPalabra - 1);

    resultado ? printf("\n La palabra ES palindroma\n") : printf("\nLa palabra NO ES palindroma\n");

    return 0;
}

void ingresarDatos()
{
    printf("\nINGRESE LA PALABRA: ");
    fflush(stdin);
    gets(palabra);
}

bool esPalindroma(tString pPalabra, int inicio, int fin)
{
    if (inicio == fin)
    {
        return true;
    }

    if (tolower(palabra[inicio]) == tolower(palabra[fin]))
    {
        esPalindroma(pPalabra, inicio + 1, fin - 1);
    }
    else
    {
        return false;
    }
}
