#include <stdio.h>
#include <stdlib.h>

int sumatoriaNumerosNaturales(int);
void ingresarDatos(int *);

int main()
{
	int cantidad;

	ingresarDatos(&cantidad);

	int sumatoria = sumatoriaNumerosNaturales(cantidad);

	printf("\nLA SUMATORIA ES IGUAL A: %d \n", sumatoria);

	return 0;
}

int sumatoriaNumerosNaturales(int n)
{
	int i;
	int total = 0;

	for (i = 1; i <= n; i++)
	{
		total += i;
	}

	return total;
}

void ingresarDatos(int *n)
{
	printf("\nINGRESE LOS N NUMEROS: ");
	scanf("%d", n);
}
