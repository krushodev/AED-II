#include <stdio.h>
#include "operacionesRectangulo.h"

int main()
{
    float base, altura;

    printf("\nIngrese la base: ");

    scanf("%f", &base);

    printf("\nIngrese la altura: ");

    scanf("%f", &altura);

    printf("\n ---- RESULTADOS ----\n");
    printf("Perimetro: %0.2f\n", perimetro(base, altura));
    printf("Area: %0.2f\n", area(base, altura));

    return 0;
}
