#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

typedef char tString[35];

typedef struct
{
    short codigo;
    int totalNuevosHisopados;
    int totalNuevosCasos;
} tLocalidad;

typedef struct Nodo
{
    tLocalidad localidad;
    struct Nodo *siguiente;
} tNodoLocalidad;

typedef struct
{
    tNodoLocalidad *inicio;
    tNodoLocalidad *fin;
    int longitud;
} tListaNodosLocalidades;

bool listaVacia(tListaNodosLocalidades);
tLocalidad datosLocalidad();

void inicializarLista();

void insertarLocalidad(tLocalidad);

void eliminarLocalidadAdelante();

void mostrarInformeLocalidades();

void menu();

tListaNodosLocalidades listaLocalidades;

int main()
{
    inicializarLista();
    menu();
    return 0;
}

void inicializarLista()
{
    listaLocalidades.inicio = NULL;
    listaLocalidades.fin = NULL;
    listaLocalidades.longitud = 0;
}

bool listaVacia(tListaNodosLocalidades pListaLocalidades)
{

    return (pListaLocalidades.longitud == 0);
}

void insertarLocalidad(tLocalidad pLocalidad)
{
    tNodoLocalidad *nuevoNodo = (tNodoLocalidad *)malloc(sizeof(tNodoLocalidad));

    nuevoNodo->localidad = pLocalidad;

    if (listaVacia(listaLocalidades))
    {
        nuevoNodo->siguiente = NULL;

        listaLocalidades.fin = nuevoNodo;
    }
    else
    {
        nuevoNodo->siguiente = listaLocalidades.inicio;
    }

    listaLocalidades.inicio = nuevoNodo;

    listaLocalidades.longitud++;

    printf("*** Localidad insertada correctamente *** \n");
}

void eliminarLocalidadAdelante()
{
    tNodoLocalidad *nodoASup = listaLocalidades.inicio;

    if (nodoASup->siguiente == NULL)
    {
        listaLocalidades.inicio = NULL;
        listaLocalidades.fin == NULL;
    }
    else
    {
        listaLocalidades.inicio = nodoASup->siguiente;
    }

    free(nodoASup);

    nodoASup = NULL;

    listaLocalidades.longitud--;

    printf("\n*** Localidad eliminada correctamente ***\n");
}

tLocalidad datosLocalidad()
{
    tLocalidad localidad;

    printf("Ingrese el codigo de la localidad\n");

    scanf("%hd", &localidad.codigo);

    printf("Ingrese el total de nuevos hisopados\n");

    scanf("%d", &localidad.totalNuevosHisopados);

    printf("Ingrese el total de nuevos casos positivos\n");

    scanf("%d", &localidad.totalNuevosCasos);

    return localidad;
}

void mostrarInformeLocalidades()
{
    tNodoLocalidad *listaAux = listaLocalidades.inicio;

    int totalNuevosHisopados = 0;

    int totalNuevosCasos = 0;

    int totalLocalidadesNuevosConCasos = 0;

    printf("\n ***********************************************\n");

    printf("Informe diario de COVID-19 en la Provincial:\n");
    printf("\nLocalidad \t Nuevos Hisopados \t Nuevos Positivos\n");

    while (listaAux != NULL)
    {
        printf("%hd \t\t\t %d \t\t\t %d\n", listaAux->localidad.codigo, listaAux->localidad.totalNuevosHisopados, listaAux->localidad.totalNuevosCasos);

        totalNuevosHisopados += listaAux->localidad.totalNuevosHisopados;
        totalNuevosCasos += listaAux->localidad.totalNuevosCasos;

        if (listaAux->localidad.totalNuevosCasos > 0)
        {
            totalLocalidadesNuevosConCasos++;
        }

        listaAux = listaAux->siguiente;
    }

    printf("\n*********************************\n");

    printf("Total de nuevos hisopados: %d\n", totalNuevosHisopados);
    printf("Total de nuevos positivos: %d\n", totalNuevosCasos);
    printf("Total de localidades con nuevos casos positivos: %d\n", totalLocalidadesNuevosConCasos);

    printf("\n ***********************************************\n");
}

void menu()
{
    char opcion;
    printf("\n\nSeleccione una opcion\n");
    printf("1 - Insertar localidad\n");
    printf("2 - Eliminar localidad\n");
    printf("3 - Mostrar informe de localidades\n");

    fflush(stdin);
    scanf(" %c", &opcion);

    switch (opcion)
    {
    case '1':
    {
        char continuar = 's';
        while (continuar == 's' || continuar == 'S')
        {

            tLocalidad localidad = datosLocalidad();
            insertarLocalidad(localidad);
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

            eliminarLocalidadAdelante();
            printf("Desea continuar? S/N: ");
            scanf(" %c", &continuar);
        }
        menu();
        break;
    }

    case '3':
    {
        mostrarInformeLocalidades();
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
