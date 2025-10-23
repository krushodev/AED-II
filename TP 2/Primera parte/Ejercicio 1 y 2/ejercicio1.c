#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef char tString[40];

typedef struct
{
    tString chacodProducto;
    tString descripcion;
    float precioUnitario;
} tProducto;

typedef struct Nodo
{
    tProducto producto;
    struct Nodo *siguiente;
} tListaProductos;

void inicializarLista();
bool listaVacia(tListaProductos *);
void insertarProducto(tProducto);
void insertarPrimerProducto(tProducto);
void insertarProductoAdelante(tProducto);
void eliminarProductoAdelante();
void insertarProductoPorPos(tProducto, int);
void eliminarProductoPorPos(int);
void mostrarProductos();
tProducto datosProducto();
void menu();

tListaProductos *listaProductos;

int main()
{
    inicializarLista(listaProductos);
    menu();

    return 0;
}

void inicializarLista()
{
    listaProductos = NULL;
}

bool listaVacia(tListaProductos *pListaProductos)
{

    return (pListaProductos == NULL);
}

void insertarProducto(tProducto pProducto)
{
    if (listaVacia(listaProductos))
    {
        insertarPrimerProducto(pProducto);
    }
    else
    {
        insertarProductoAdelante(pProducto);
    }
}

void insertarPrimerProducto(tProducto pProducto)
{
    tListaProductos *nuevoNodo = (tListaProductos *)malloc(sizeof(tListaProductos));

    nuevoNodo->producto = pProducto;

    nuevoNodo->siguiente = NULL;

    listaProductos = nuevoNodo;

    printf("Producto agregado exitosamente \n");
}

void insertarProductoAdelante(tProducto pProducto)
{
    tListaProductos *nuevoNodo = (tListaProductos *)malloc(sizeof(tListaProductos));

    nuevoNodo->producto = pProducto;

    nuevoNodo->siguiente = listaProductos;

    listaProductos = nuevoNodo;

    printf("\n*** Producto agregado exitosamente ***\n");
}

void eliminarProductoAdelante()
{
    tListaProductos *nodoASup = listaProductos;

    listaProductos = nodoASup->siguiente;

    free(nodoASup);

    nodoASup = NULL;

    printf("\n*** Producto eliminado exitosamente ***\n");
}

void insertarProductoPorPos(tProducto pProducto, int pPos)
{

    if (pPos == 1)
    {
        insertarPrimerProducto(pProducto);
    }
    else
    {
        tListaProductos *nuevoNodo, *listaAux = listaProductos;

        int i;

        nuevoNodo = (tListaProductos *)malloc(sizeof(tListaProductos));

        for (i = 1; i < pPos; i++)
        {

            listaAux = listaAux->siguiente;
        }

        nuevoNodo->producto = pProducto;

        nuevoNodo->siguiente = listaAux->siguiente;

        listaAux->siguiente = nuevoNodo;

        printf("Producto agregado exitosamente en la pos: %d\n", pPos);
    }
}
void eliminarProductoPorPos(int pPos)
{

    if (pPos == 1)
    {
        eliminarProductoAdelante();
    }
    else
    {
        tListaProductos *nodoASup, *listaAux = listaProductos;

        int i;

        for (i = 1; i < pPos; i++)
        {
            listaAux = listaAux->siguiente;
        }

        nodoASup = listaAux->siguiente;

        listaAux->siguiente = nodoASup->siguiente;

        free(nodoASup);

        nodoASup = NULL;

        printf("Producto eliminado exitosamente en la pos: %d\n", pPos);
    }
}

void mostrarProductos()
{

    tListaProductos *listaAux = (tListaProductos *)malloc(sizeof(tListaProductos));

    listaAux = listaProductos;

    printf("\nLISTA DE PRODUCTOS: \n\n");

    while (listaAux != NULL)
    {
        printf("%s \n", listaAux->producto.descripcion);
        listaAux = listaAux->siguiente;
    }
}

tProducto datosProducto()
{
    tProducto producto;
    printf("Ingrese el codigo \n");
    scanf(" %s", producto.chacodProducto);
    printf("Ingrese la descripcion\n ");
    scanf(" %s", producto.descripcion);
    printf("Ingrese el precio unitario\n");
    scanf("%lf", producto.precioUnitario);

    return producto;
}

void menu()
{
    char opcion;
    printf("\n\nSeleccione una opcion\n");
    printf("1 - Insertar producto\n");
    printf("2 - Insertar producto en una posicion\n");
    printf("3 - Eliminar producto\n");
    printf("4 - Eliminar producto en una posicion\n");
    printf("5 - Mostrar productos\n");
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
        int pos;
        printf("Ingrese la posicion en la que quiere insertar el producto: ");
        scanf("%i", &pos);
        tProducto producto = datosProducto();
        insertarProductoPorPos(producto, pos);
        menu();
        break;
    }

    case '3':
    {
        char continuar = 's';
        while (continuar == 's' || continuar == 'S')
        {

            eliminarProductoAdelante();
            printf("Desea continuar? S/N: ");
            scanf(" %c", &continuar);
        }
        menu();
        break;
    }

    case '4':
    {
        int pos;
        printf("Ingrese la posicion en la que quiere eliminar el producto: ");
        scanf("%i", &pos);
        eliminarProductoPorPos(pos);
        menu();
        break;
    }

    case '5':
    {
        mostrarProductos(listaProductos);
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