#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

typedef char tString[35];

typedef struct
{
    tString nombre;
    tString apellido;
    tString domicilio;
    short tipoMenu;
    int cantidadViandas;
} tCliente;

typedef struct Nodo
{
    tCliente cliente;
    struct Nodo *siguiente;
} tNodoCliente;

typedef struct
{
    tNodoCliente *inicio;
    tNodoCliente *fin;
    int longitud;
} tListaNodosClientes;

bool listaVacia(tListaNodosClientes);
tCliente datosCliente();

void inicializarLista();

void insertarCliente(tCliente);
void insertarClientePorPos(tCliente, int);

void eliminarClienteAdelante();
void eliminarClientePorPos(int);

void mostrarListaPedidosTipoVianda(int);
void mostrarCantidadViandasPorTipo();

void menu();

tListaNodosClientes listaClientes;

int main()
{
    inicializarLista();
    menu();
    return 0;
}

void inicializarLista()
{
    listaClientes.inicio = NULL;
    listaClientes.fin = NULL;
    listaClientes.longitud = 0;
}

bool listaVacia(tListaNodosClientes pListaClientes)
{

    return (pListaClientes.longitud == 0);
}

void insertarCliente(tCliente pCliente)
{
    tNodoCliente *nuevoNodo = (tNodoCliente *)malloc(sizeof(tNodoCliente));

    nuevoNodo->cliente = pCliente;

    if (listaVacia(listaClientes))
    {
        nuevoNodo->siguiente = NULL;

        listaClientes.fin = nuevoNodo;
    }
    else
    {
        nuevoNodo->siguiente = listaClientes.inicio;
    }

    listaClientes.inicio = nuevoNodo;

    listaClientes.longitud++;

    printf("*** Cliente insertado correctamente *** \n");
}

void eliminarClienteAdelante()
{
    tNodoCliente *nodoASup = listaClientes.inicio;

    if (nodoASup->siguiente == NULL)
    {
        listaClientes.inicio = NULL;
        listaClientes.fin == NULL;
    }
    else
    {
        listaClientes.inicio = nodoASup->siguiente;
    }

    free(nodoASup);

    nodoASup = NULL;

    listaClientes.longitud--;

    printf("\n*** Cliente eliminada correctamente ***\n");
}

void insertarClientePorPos(tCliente pCliente, int pPos)
{

    if (pPos > listaClientes.longitud)
    {
        printf("\nERROR: No puedes insertar un cliente en esa posicion\n");

        return;
    }
    else
    {

        tNodoCliente *nuevoNodo, *listaAux = listaClientes.inicio;

        int i;

        nuevoNodo = (tNodoCliente *)malloc(sizeof(tNodoCliente));

        for (i = 1; i < pPos; i++)
        {
            listaAux = listaAux->siguiente;
        }

        nuevoNodo->cliente = pCliente;

        nuevoNodo->siguiente = listaAux->siguiente;

        listaAux->siguiente = nuevoNodo;

        listaClientes.longitud++;

        printf("\n *** Cliente insertado correctamente en la pos: %d \n", pPos);
    }
}
void eliminarClientePorPos(int pPos)
{

    if (pPos == 1)
    {
        eliminarClienteAdelante();
    }
    else
    {
        if (pPos > listaClientes.longitud)
        {
            printf("\nERROR: No puedes eliminar un cliente en esa posicion\n");

            return;
        }

        tNodoCliente *nodoASup, *listaAux = listaClientes.inicio;

        int i;

        for (i = 1; i < pPos; i++)
        {
            listaAux = listaAux->siguiente;
        }

        nodoASup = listaAux->siguiente;

        if (nodoASup->siguiente == NULL)
        {
            listaAux->siguiente = NULL;
            listaClientes.fin = listaAux;
        }
        else
        {
            listaAux->siguiente = nodoASup->siguiente;
        }

        listaClientes.longitud--;

        free(nodoASup);

        nodoASup = NULL;

        printf("Cliente eliminado correctamente en la pos: %d\n", pPos);
    }
}

tCliente datosCliente()
{
    tCliente cliente;

    printf("Ingrese el nombre del cliente\n");

    gets(cliente.nombre);

    printf("Ingrese el apellido del cliente \n");

    gets(cliente.apellido);

    fflush(stdin);

    printf("Ingrese el domicilio del cliente \n");

    gets(cliente.domicilio);

    fflush(stdin);

    printf("Ingrese el tipo de menú del cliente (1-light, 2-Sin sal, 3-Común) \n ");

    scanf("%hd", &cliente.tipoMenu);

    printf("Ingrese la cantidad de viandas\n ");
    scanf("%d", &cliente.cantidadViandas);

    return cliente;
}

void mostrarCantidadViandasPorTipo()
{
    tNodoCliente *listaAux = listaClientes.inicio;

    struct
    {
        int light;
        int sinSal;
        int comun;
    } contadores;

    contadores.comun = 0;
    contadores.light = 0;
    contadores.sinSal = 0;

    while (listaAux != NULL)
    {
        switch (listaAux->cliente.tipoMenu)
        {
        case 1:
            contadores.light++;
            break;
        case 2:
            contadores.sinSal++;
            break;
        case 3:
            contadores.comun++;
            break;

        default:
            break;
        }
        listaAux = listaAux->siguiente;
    }

    printf("\n*** Cantidad de viandas por tipo a confeccionar para entrega ***\n");
    printf("\nTipo \t Cantidad\n");
    printf("\n--------------------------\n");
    printf("Light: \t %d\n", contadores.light);
    printf("Sin Sal: \t %d\n", contadores.sinSal);
    printf("Común: \t %d\n", contadores.comun);
}

void mostrarListaPedidosTipoVianda(int pTipoVianda)
{
    tNodoCliente *listaAux = listaClientes.inicio;

    switch (pTipoVianda)
    {
    case 1:
        printf("\n*** Pedidos de Viandas Light ***\n");
        break;
    case 2:
        printf("\n*** Pedidos de Viandas Sin Sal ***\n");
        break;
    case 3:
        printf("\n*** Pedidos de Viandas Común ***\n");
        break;
    default:
        return;
        break;
    }

    printf("\nNombre y Apellido \t Domicilio \t Cantidad pedida\n");
    printf("\n---------------------------------------------------\n");

    int cantClientes = 0;

    while (listaAux != NULL)
    {
        if (listaAux->cliente.tipoMenu == pTipoVianda)
        {
            printf("\n%s %s \t %s \t %d\n", listaAux->cliente.nombre, listaAux->cliente.apellido, listaAux->cliente.domicilio, listaAux->cliente.cantidadViandas);
            cantClientes++;
        }
        listaAux = listaAux->siguiente;
    }

    printf("\n Total clientes: %d", cantClientes);
}

void menu()
{
    char opcion;
    printf("\n\nSeleccione una opcion\n");
    printf("1 - Insertar cliente\n");
    printf("2 - Insertar cliente en una posicion\n");
    printf("3 - Eliminar cliente\n");
    printf("4 - Eliminar cliente en una posicion\n");
    /* printf("5 - Informe cantidad de viandas de cada tipo\n"); */

    fflush(stdin);
    scanf(" %c", &opcion);

    switch (opcion)
    {
    case '1':
    {
        char continuar = 's';
        while (continuar == 's' || continuar == 'S')
        {

            tCliente cliente = datosCliente();
            insertarCliente(cliente);
            printf("Desea continuar? S/N: ");
            scanf(" %c", &continuar);
        }
        menu();
        break;
    }

    case '2':
    {
        int pos;
        printf("Ingrese la posicion en la que quiere insertar el cliente; ");
        scanf("%i", &pos);
        tCliente cliente = datosCliente();
        insertarClientePorPos(cliente, pos);
        menu();
        break;
    }

    case '3':
    {
        char continuar = 's';
        while (continuar == 's' || continuar == 'S')
        {

            eliminarClienteAdelante();
            printf("Desea continuar? S/N: ");
            scanf(" %c", &continuar);
        }
        menu();
        break;
    }

    case '4':
    {
        int pos;
        printf("Ingrese la posicion en la que quiere eliminar el cliente: ");
        scanf("%i", &pos);
        eliminarClientePorPos(pos);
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