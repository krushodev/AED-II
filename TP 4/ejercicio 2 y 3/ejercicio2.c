#include <stdio.h>

typedef char tString[35];


typedef struct 
{
    int codigo;
    tString descripcion;
} tProducto;

typedef struct 
{
    int codigo;
    tString parentesco;
} tPariente;

typedef struct Nodo
{
    tProducto producto;
    struct Nodo *hijoIzq;
    struct Nodo *hijoDer;
} tArbolTipoProductos;

typedef struct Nodo
{
    tPariente pariente;
    struct Nodo *hijoIzq;
    struct Nodo *hijoDer;
} tArbolTipoParientes;


int main() 
{
return 0;
}
