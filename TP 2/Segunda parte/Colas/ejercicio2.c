/*
Se necesita procesar los datos de los llamados que ingresan al call center de una empresa de
telecomunicaciones. Para ello se implementa una cola, en donde cada nodo contiene los siguientes datos:
nombre y apellido, número de teléfono, DNI, código de lugar de procedencia (01-Corrientes 02-Chaco).
Se solicita escribir las funciones para:
a) Conocer la cantidad de llamadas provenientes de cada lugar de procedencia y la cantidad total
de llamadas en cola de espera.
b) Generar un listado que incluya los números telefónicos de las llamadas provenientes de
Corrientes.
Tener en cuenta que se deben realizar las operaciones básicas necesarias para la manipulación de la cola con
punteros.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_CAD 35

typedef char tString[MAX_CAD];

typedef struct
{
    int dni;
    tString nombre;
    tString apellido;
    int telefono;
    short codProcedencia;
} tLlamado;

typedef struct nodo
{
    tLlamado llamado;
    struct nodo *siguiente;
} tNodoLlamado;

typedef struct
{
    tNodoLlamado *principio;
    tNodoLlamado *final;
    int longitud;
} tColaLlamados;

void inicializarCola();
bool colaVacia(tColaLlamados);
void agregarLlamado(tLlamado);
void quitarLlamado();
void visualizarLlamados();
tLlamado datosLlamado();
int cantidadLlamadosPorProcedencia(short);
void visualizarListadoNumerosCorrientes();

void menu();

tColaLlamados llamados;

int main()
{
    inicializarCola();
    menu();
    return 0;
}

void inicializarCola()
{
    llamados.principio = NULL;
    llamados.final = NULL;
    llamados.longitud = 0;
}

bool colaVacia(tColaLlamados pLlamados)
{

    return (llamados.principio == NULL && llamados.final == NULL);
}

void agregarLlamado(tLlamado pLlamado)
{

    tNodoLlamado *nuevoNodo = (tNodoLlamado *)malloc(sizeof(tNodoLlamado));

    nuevoNodo->llamado = pLlamado;

    nuevoNodo->siguiente = NULL;

    if (colaVacia(llamados))
    {

        llamados.principio = nuevoNodo;
        llamados.final = nuevoNodo;
    }
    else
    {

        llamados.final->siguiente = nuevoNodo;

        llamados.final = nuevoNodo;
    }

    llamados.longitud++;

    printf("Llamado agregado correctamente\n");
}

void quitarllamado()
{
    if (colaVacia(llamados))
    {
        printf("\nNo hay llamados para atender\n");
    }
    else
    {

        tNodoLlamado *nodoASup = llamados.principio;

        if (llamados.principio == llamados.final)
        {
            inicializarCola();
        }
        else
        {
            llamados.principio = nodoASup->siguiente;
        }

        printf("\nLlamado atendido: %s %s\n", nodoASup->llamado.nombre, nodoASup->llamado.nombre);

        free(nodoASup);

        nodoASup = NULL;
    }
}

void visualizarListadoNumerosCorrientes()
{
    printf("\nLista de numeros provenientes de Corrientes\n");
    if (colaVacia(llamados))
    {
        printf("\nNo hay clientes en espera\n");
    }
    else
    {

        tNodoLlamado *listaAux = llamados.principio;

        int contador = 1;

        while (listaAux != NULL)
        {
            if (listaAux->llamado.codProcedencia == 1)
            {
                printf("Numero %d. %d\n", contador, listaAux->llamado.telefono);
            }

            contador++;

            listaAux = listaAux->siguiente;
        }
    }
}

int cantidadLlamadosPorProcedencia(short pCodProcedencia)
{
    if (pCodProcedencia != 1 && pCodProcedencia != 2)
    {
        printf("\nOpcion de codigo de procedencia incorrecta");
        return 0;
    }

    tNodoLlamado *listaAux = llamados.principio;

    int cantidad = 0;

    while (listaAux != NULL)
    {
        if (listaAux->llamado.codProcedencia == pCodProcedencia)
        {
            cantidad++;
        }

        listaAux = listaAux->siguiente;
    }

    return cantidad;
}

tLlamado datosLlamado()
{
    tLlamado llamado;

    printf("Ingrese los datos del llamado\n");
    fflush(stdin);

    printf("Nombre del cliente:");
    gets(llamado.nombre);

    fflush(stdin);

    printf("Apellido del cliente:");
    gets(llamado.apellido);

    fflush(stdin);

    printf("DNI:");
    scanf("%d", &llamado.dni);

    printf("Telefono:");
    scanf("%d", &llamado.telefono);

    printf("Lugar de procedencia (1- Corrientes 2- Chaco):");
    scanf("%d", &llamado.codProcedencia);

    return llamado;
}

void menu()
{
    int opcion;

    printf("\nSeleccione una opcion:\n");
    printf("1. Insertar llamado\n");
    printf("2. Quitar llamado\n");
    printf("3. Visualizar cantidad total de llamadas\n");
    printf("4. Visualizar cantidad de personas por procedencia\n");
    printf("5. Visualizar listado de numeros provenientes de Corrientes\n");
    printf("6. Salir\n");
    fflush(stdin);
    scanf("%d", &opcion);

    switch (opcion)
    {
    case 1:
    {
        tLlamado llamado = datosLlamado();

        agregarllamado(llamado);
        menu();
        break;
    }
    case 2:
    {
        quitarllamado();
        menu();
        break;
    }

    case 4:
    {
        short codProcedencia;

        printf("Elija el lugar de procedencia (1- Corrientes 2- Chaco): ");
        scanf("%hd", &codProcedencia);

        int cantidad = cantidadClientesPorMotivo(codProcedencia);

        printf("\nLA CANTIDAD DE LLAMADAS ES: %d", cantidad);

        menu();
        break;
    }

    case 5:
    {
        visualizarListadoNumerosCorrientes();
        menu();
        break;
    }

    case 6:
        printf("Has cerrado sesion\n");
        break;
    }
}