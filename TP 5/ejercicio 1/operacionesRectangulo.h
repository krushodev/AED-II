#include <stdio.h>

float perimetro(float, float);

float area(float, float);

float perimetro(float pBase, float pAltura)
{
    return (2 * pBase) + (2 * pAltura);
}

float area(float pBase, float pAltura)
{
    return pBase * pAltura;
}
