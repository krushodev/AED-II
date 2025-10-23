
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

typedef char tString[40];

typedef struct
{
    int codigo;
    int codigoRubro;
    int cantidad;
    float precioUnitario;
    tString descripcion;
} tProducto;

typedef struct Nodo
{
    tProducto producto;
    struct Nodo *siguiente;
} tNodoProducto;

typedef struct
{
    tNodoProducto *cima;
    int longitud;
} tPilaNodosProductos;

void inicializarLista();

bool listaVacia(tPilaNodosProductos);
tProducto datosProducto();

void insertarProducto(tProducto);

void eliminarProducto();
float recaudacionTotal();

void menu();

tPilaNodosProductos productos;

int main()
{
    inicializarLista();
    menu();
    return 0;
}

void inicializarLista()
{
    productos.cima = NULL;
    productos.longitud = 0;
}

bool listaVacia(tPilaNodosProductos pProductos)
{

    return (pProductos.longitud == 0);
}

void insertarProducto(tProducto pProducto)
{
    tNodoProducto *nuevoNodo = (tNodoProducto *)malloc(sizeof(tNodoProducto));

    nuevoNodo->producto = pProducto;

    if (listaVacia(productos))
    {
        nuevoNodo->siguiente = NULL;

        productos.cima = nuevoNodo;
    }
    else
    {
        nuevoNodo->siguiente = productos.cima;
    }

    productos.longitud++;

    printf("*** Producto insertado correctamente *** \n");
}

void eliminarProducto()
{
    tNodoProducto *nodoASup = productos.cima;

    if (nodoASup->siguiente == NULL)
    {
        productos.cima = NULL;
    }
    else
    {
        productos.cima = nodoASup->siguiente;
    }

    free(nodoASup);

    nodoASup = NULL;

    productos.longitud--;

    printf("\n*** Producto eliminado correctamente ***\n");
}

int cantidadproducto()
{
    return productos.longitud;
}

tProducto datosProducto()
{
    tProducto producto;

    printf("Ingrese el codigo del producto: \n");
    scanf("%d", &producto.codigo);

    printf("Ingrese el codigo de rubro del producto: \n");
    scanf("%d", &producto.codigoRubro);

    printf("Ingrese la cantidad: \n");
    scanf("%d", &producto.cantidad);

    printf("Ingrese el precio unitario: \n");
    scanf("%d", &producto.precioUnitario);

    fflush(stdin);

    printf("Ingrese la descripcion: \n");
    gets(producto.descripcion);

    return producto;
}

float recaudacionTotal()
{
    tNodoProducto *listaAux = productos.cima;

    int total = 0;

    while (listaAux != NULL)
    {
        total += listaAux->producto.precioUnitario;

        listaAux = listaAux->siguiente;
    }

    return total;
}

void menu()
{
    char opcion;
    printf("\n\nSeleccione una opcion\n");
    printf("1 - Insertar producto\n");
    printf("2 - Eliminar producto\n");
    printf("3 - Mostrar total recaudado\n");

    fflush(stdin);
    scanf(" %c", &opcion);

    switch (opcion)
    {
    case '1':
    {
        char continuar = 's';
        while (continuar == 's' || continuar == 'S')
        {

            tProducto producto = datosProducto();
            insertarProducto(producto);
            printf("Desea continuar? S/N: ");
            scanf(" %c", &continuar);
        }
        menu();
        break;
    }

    case '2':
    {
        eliminarProducto();
        menu();
        break;
    }

    case '3':
    {
        float total = recaudacionTotal();
        printf("\nEL TOTAL ES: %0.2f \n", total);
        menu();
        break;
    }

    default:
    {
        printf("Opcion incorrecta vuelve a intentarlo\n");
        menu();
        break;
    }
    }
}
