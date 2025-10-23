
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

typedef char tString[35];

typedef struct
{
    int numero;
    tString origen;
    tString destino;
    tString horaEmbarque;
    int estado;
    int posicion;
} tVuelo;

typedef struct Nodo
{
    tVuelo vuelo;
    struct Nodo *siguiente;
} tNodoVuelo;

typedef struct
{
    tNodoVuelo *inicio;
    tNodoVuelo *fin;
    int longitud;
} tListaNodosVuelos;

bool listaVacia(tListaNodosVuelos);
tVuelo datosVuelo();

void inicializarLista();

void insertarVuelo(tVuelo);

void eliminarVueloAdelante();

void mostrarInformeVuelos(int);

void menu();

tListaNodosVuelos listaVuelos;

int main()
{
    inicializarLista();
    menu();
    return 0;
}

void inicializarLista()
{
    listaVuelos.inicio = NULL;
    listaVuelos.fin = NULL;
    listaVuelos.longitud = 0;
}

bool listaVacia(tListaNodosVuelos pListaVuelos)
{

    return (pListaVuelos.longitud == 0);
}

void insertarVuelo(tVuelo pVuelo)
{
    tNodoVuelo *nuevoNodo = (tNodoVuelo *)malloc(sizeof(tNodoVuelo));

    nuevoNodo->vuelo = pVuelo;

    if (listaVacia(listaVuelos))
    {
        nuevoNodo->siguiente = NULL;

        listaVuelos.inicio = nuevoNodo;

        listaVuelos.fin = nuevoNodo;
    }
    else
    {
        tNodoVuelo *listaAux = listaVuelos.inicio;

        int contPos = 1;

        while (listaAux != NULL)
        {
            bool esMenor = strcmp(pVuelo.horaEmbarque, listaAux->vuelo.horaEmbarque) == -1;

            /* if (esMenor)
            {

            } */
        }

        listaAux = listaAux->siguiente;
        contPos++;
    }

    nuevoNodo->siguiente = listaVuelos.inicio;

    listaVuelos.longitud++;

    printf("*** Vuelo insertado correctamente *** \n");
}

void eliminarVueloAdelante()
{
    tNodoVuelo *nodoASup = listaVuelos.inicio;

    if (nodoASup->siguiente == NULL)
    {
        listaVuelos.inicio = NULL;
        listaVuelos.fin == NULL;
    }
    else
    {
        listaVuelos.inicio = nodoASup->siguiente;
    }

    free(nodoASup);

    nodoASup = NULL;

    listaVuelos.longitud--;

    printf("\n***Vuelo eliminado correctamente ***\n");
}

tVuelo datosVuelo()
{
    tVuelo vuelo;

    printf("Ingrese el numero de vuelo\n");

    scanf("%hd", &vuelo.numero);

    printf("Ingrese el origen del vuelo\n");

    gets(vuelo.origen);

    printf("Ingrese el destino del vuelo\n");

    gets(vuelo.destino);

    printf("Ingrese la hora de embarque (Ej: 14.45 hs)\n");

    gets(vuelo.horaEmbarque);

    printf("Ingrese el estado del vuelo (1-En horario 2-Con demoras 3-Cancelado)\n");

    gets(vuelo.horaEmbarque);

    return vuelo;
}

void mostrarInformeVuelos(int pEstadoVuelo)
{
    tNodoVuelo *listaAux = listaVuelos.inicio;

    int contador = 0;

    switch (pEstadoVuelo)
    {
    case 1:
    {
        printf("Vuelos en horario");
        break;
    }
    case 2:
    {
        printf("Vuelos con demoras");
        break;
    }

    case 3:
    {
        printf("Vuelos con cancelados");
        break;
    }
    }

    while (listaAux != NULL)
    {
        if (listaAux->vuelo.estado == pEstadoVuelo)
        {
            printf("...");
            contador++;
        }

        listaAux = listaAux->siguiente;
    }

    printf("La cantidad es: %d", contador);
}

void menu()
{
    char opcion;
    printf("\n\nSeleccione una opcion\n");
    printf("1 - Insertar vuelo\n");
    printf("2 - Eliminar vuelo\n");
    printf("3 - Mostrar informe de vueloes\n");

    fflush(stdin);
    scanf(" %c", &opcion);

    switch (opcion)
    {
    case '1':
    {
        char continuar = 's';
        while (continuar == 's' || continuar == 'S')
        {

            tVuelo vuelo = datosVuelo();
            insertarVuelo(vuelo);
            printf("Desea continuar? S/N: ");
            scanf(" %c", &continuar);
        }
        menu();
        break;
    }

    case '2':
    {
        char continuar = 's';
        while (continuar == 's' || continuar == 'S')
        {

            eliminarVueloAdelante();
            printf("Desea continuar? S/N: ");
            scanf(" %c", &continuar);
        }
        menu();
        break;
    }

    case '3':
    {
        mostrarInformevueloes();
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
