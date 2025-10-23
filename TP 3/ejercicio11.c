#include <stdio.h>
#include <stdlib.h>

int factorial(int);
void mostrarFactorial(int);
void ingresarDatos(int *);

int main()
{
    int numero;
    ingresarDatos(&numero);
    mostrarFactorial(numero);

    return 0;
}

void mostrarFactorial(int num)
{
    int resultado = factorial(num);

    printf("\nLA FUNCION FACTORIAL DE %d ES IGUAL A: %d \n", num, resultado);
}

void ingresarDatos(int *n)
{
    printf("\n INGRESE EL NUMERO: ");
    scanf("%d", n);
}

int factorial(int num)
{
    if (num == 1)
    {
        return num;
    }
    else
    {
        return factorial(num - 1) * num;
    }
}
