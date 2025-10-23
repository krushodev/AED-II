#include <stdio.h>
#include "operacionesBasicas.h"

int main()
{
    float a, b;
    short operacion;

    printf("\nIngrese el primer valor: ");

    scanf("%f", &a);

    printf("\nIngrese el segundo valor: ");

    scanf("%f", &b);

    printf("\nIngrese una operacion (1. Suma | 2. Resta | 3. Multiplicacion | 4. Division): ");

    scanf("%hd", &operacion);

    printf("\n ---- RESULTADO ----\n");

    switch (operacion)
    {
    case 1:
    {
        printf("%0.2f + %0.2f = %0.2f\n", a, b, suma(a, b));
        break;
    }

    case 2:
    {
        printf("%0.2f - %0.2f = %0.2f\n", a, b, resta(a, b));
        break;
    }

    case 3:
    {
        printf("%0.2f x %0.2f = %0.2f\n", a, b, multiplicacion(a, b));
        break;
    }

    case 4:
    {
        printf("%0.2f / %0.2f = %0.2f\n", a, b, division(a, b));
        break;
    }

    default:
        break;
    }

    return 0;
}
