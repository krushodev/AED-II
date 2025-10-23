/*
En la recepción de un banco, la recepcionista entrega un ticket con el número de atención a cada persona.
El sistema almacena los siguientes datos de cada turno: número de turno, nombre del cliente y motivo (1.
transacción 2. consulta). Además de las operaciones básicas para el manejo de la cola con punteros, se
solicita disponer de:
a) una función que devuelva la cantidad de personas que están esperando un turno para realizar una
“transacción”
b) una función que devuelva la cantidad de personas que están esperando un turno para realizar una
“consulta”
c) un listado que permita visualizar el orden, nombre y motivo de cada persona en la cola.
d) Implementar un menú principal que contenga todas las operaciones disponibles.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_CAD 35

typedef char tString[MAX_CAD];

typedef struct
{
    short motivo;
    tString nombre;
    int numero;
} tTurno;

typedef struct nodo
{
    tTurno turno;
    struct nodo *siguiente;
} tNodoTurno;

typedef struct
{
    tNodoTurno *principio;
    tNodoTurno *final;
    int longitud;
} tColaTurnos;

void inicializarCola();
bool colaVacia(tColaTurnos);
void agregarTurno(tTurno);
void quitarTurno();
void visualizarTurnos();
tTurno datosTurno();
int cantidadClientesPorMotivo(short);

void menu();

tColaTurnos turnos;

int main()
{
    inicializarCola();
    menu();
    return 0;
}

void inicializarCola()
{
    turnos.principio = NULL;
    turnos.final = NULL;
    turnos.longitud = 0;
}

bool colaVacia(tColaTurnos pTurnos)
{

    return (turnos.principio == NULL && turnos.final == NULL);
}

void agregarTurno(tTurno pTurno)
{

    tNodoTurno *nuevoNodo = (tNodoTurno *)malloc(sizeof(tNodoTurno));

    nuevoNodo->turno = pTurno;

    nuevoNodo->siguiente = NULL;

    if (colaVacia(turnos))
    {

        turnos.principio = nuevoNodo;
        turnos.final = nuevoNodo;
    }
    else
    {

        turnos.final->siguiente = nuevoNodo;

        turnos.final = nuevoNodo;
    }

    turnos.longitud++;

    nuevoNodo->turno.numero = turnos.longitud;

    printf("Turno agregado correctamente\n");
}

void quitarTurno()
{
    if (colaVacia(turnos))
    {
        printf("\nNo hay clientes para atender\n");
    }
    else
    {

        tNodoTurno *nodoASup = turnos.principio;

        if (turnos.principio == turnos.final)
        {
            inicializarCola();
        }
        else
        {
            turnos.principio = nodoASup->siguiente;
        }

        printf("\nCliente atendido: %s\n", nodoASup->turno.nombre);

        free(nodoASup);

        nodoASup = NULL;
    }
}

void visualizarTurnos()
{
    printf("\nLista de turnos\n");
    if (colaVacia(turnos))
    {
        printf("\nNo hay clientes en espera\n");
    }
    else
    {
        printf("\nOrden\tNombre\tMotivo\n");

        tNodoTurno *listaAux = turnos.principio;

        while (listaAux != NULL)
        {
            printf("%d\t%s\t%s\n",
                   listaAux->turno.numero,
                   listaAux->turno.nombre,
                   listaAux->turno.motivo == 1 ? "Transaccion" : "Consulta");

            listaAux = listaAux->siguiente;
        }
    }
}

int cantidadClientesPorMotivo(short pMotivo)
{
    if (pMotivo != 1 && pMotivo != 2)
    {
        printf("\n Opcion de motivo incorrecta");
        return 0;
    }

    tNodoTurno *listaAux = turnos.principio;

    int cantidad = 0;

    while (listaAux != NULL)
    {
        if (listaAux->turno.motivo == pMotivo)
        {
            cantidad++;
        }

        listaAux = listaAux->siguiente;
    }

    return cantidad;
}

tTurno datosTurno()
{
    tTurno turno;

    printf("Ingrese los datos del turno\n");
    fflush(stdin);
    printf("Nombre del cliente:");

    gets(turno.nombre);

    fflush(stdin);

    printf("Motivo de turno (1- Transaccion 2- Consulta):");
    scanf("%hd", &turno.motivo);

    return turno;
}

void menu()
{
    int opcion;

    printf("\nSeleccione una opcion:\n");
    printf("1. Insertar turno\n");
    printf("2. Quitar turno\n");
    printf("3. Visualizar turnos\n");
    printf("4. Visualizar cantidad de personas por motivo\n");
    printf("5. Salir\n");
    fflush(stdin);
    scanf("%d", &opcion);

    switch (opcion)
    {
    case 1:
    {
        tTurno turno = datosTurno();

        agregarTurno(turno);
        menu();
        break;
    }
    case 2:
    {
        quitarTurno();
        menu();
        break;
    }
    case 3:
    {
        visualizarTurnos();
        menu();
        break;
    }

    case 4:
    {
        short motivoConsulta;

        printf("Elija el motivo de turno (1- Transaccion 2- Consulta): ");
        scanf("%hd", &motivoConsulta);

        int cantidad = cantidadClientesPorMotivo(motivoConsulta);

        printf("\nLA CANTIDAD DE PERSONAS ES: %d", cantidad);

        menu();
        break;
    }

    case 5:
        printf("Has cerrado sesion\n");
        break;
    }
}
