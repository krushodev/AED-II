#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX 20

typedef char tString[MAX];

typedef struct
{
    int id;
    tString descripcion;
} tElemento;

typedef struct Nodo
{

    tElemento elemento;
    struct Nodo *siguiente;
} tNodoElemento;

typedef struct
{
    tNodoElemento *inicio;
    tNodoElemento *final;
    int longitud;

} tListaNodosElementos;

void inicializarLista(tListaNodosElementos);
bool listaVacia(tListaNodosElementos);
void insertarElemento(tListaNodosElementos, tElemento);
void visualizarElementos(tListaNodosElementos);

void inicializarLista(tListaNodosElementos pListaNodosElementos)
{
    pListaNodosElementos.inicio = NULL;
    pListaNodosElementos.final = NULL;
    pListaNodosElementos.longitud = 0;
}

bool listaVacia(tListaNodosElementos pListaNodosElementos)
{
    return pListaNodosElementos.longitud <= 0;
}

void insertarElemento(tListaNodosElementos pListaNodosElementos, tElemento pElemento)
{
    tNodoElemento *nuevoNodo = (tNodoElemento *)malloc(sizeof(tNodoElemento));

    nuevoNodo->elemento = pElemento;

    if (listaVacia(pListaNodosElementos))
    {
        pListaNodosElementos.inicio = nuevoNodo;
        pListaNodosElementos.final = nuevoNodo;
        nuevoNodo->siguiente = NULL;
    }
    else
    {
        nuevoNodo->siguiente = pListaNodosElementos.inicio;
        pListaNodosElementos.inicio = nuevoNodo;
    }

    pListaNodosElementos.longitud++;
}

void visualizarElementos(tListaNodosElementos pListaNodosElementos)
{
    tNodoElemento *listaAux = pListaNodosElementos.inicio;

    printf("\n----- LISTA DE ELEMENTOS -----\n");

    int contador = 1;
    while (listaAux != NULL)
    {
        printf("\n%d. ID: %d | Descripcion: %s", contador, listaAux->elemento.id, listaAux->elemento.descripcion);

        listaAux = listaAux->siguiente;
    }
}