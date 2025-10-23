#include <stdio.h>
#include <stdlib.h>

int fibonacci(int);
void mostrarSucesionFibonacci(int);
void ingresarDatos(int *);

int main()
{
    int numero;
    ingresarDatos(&numero);
    mostrarSucesionFibonacci(numero);

    return 0;
}

void mostrarSucesionFibonacci(int num)
{
    int resultado = fibonacci(num);

    printf("\nLA SUCESION ES IGUAL A: %d \n", resultado);
}

void ingresarDatos(int *n)
{
    printf("\n INGRESE EL NUMERO: ");
    scanf("%d", n);
}

int fibonacci(int num)
{
    if (num == 1)
    {
        return num;
    }
    return fibonacci(num - 1) + fibonacci(num - 2);
}
