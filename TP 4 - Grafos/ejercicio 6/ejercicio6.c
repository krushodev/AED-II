#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#define N 10

typedef int tVertice;
typedef float tPeso;

typedef bool tConjuntoVertices[N];
typedef tPeso tConjuntoAristas[N][N];

typedef struct
{
    tVertice origen;
    tVertice destino;
    tPeso peso;
} tArista;

typedef struct
{
    tConjuntoVertices vertices;
    tConjuntoAristas aristas;

} tGrafoPonderado;

tGrafoPonderado grafo;

void incializarGrafo(tGrafoPonderado *);
void insertarVertice(tGrafoPonderado *, tVertice);
void insertarArista(tGrafoPonderado *, tArista);
void visualizarMatriz(tGrafoPonderado);
bool existeVertice(tGrafoPonderado, tVertice);
bool existeArista(tGrafoPonderado, tArista);

void menu();

int main()
{
    incializarGrafo(&grafo);
    menu();
    return 0;
}

void incializarGrafo(tGrafoPonderado *pGrafoNoPonderado)
{
    int i, j;

    for (i = 0; i < N; i++)
        pGrafoNoPonderado->vertices[i] = false;
    {
        for (j = 0; j < N; j++)
        {
            pGrafoNoPonderado->aristas[i][j] = 0.00;
        }
    }
}

void insertarVertice(tGrafoPonderado *pGrafoNoPonderado, tVertice pVertice)
{
    pGrafoNoPonderado->vertices[pVertice] = true;

    printf("\nVertice %d insertado\n", pVertice);
}

void insertarArista(tGrafoPonderado *pGrafoNoPonderado, tArista pArista)
{
    bool aristaValida = existeVertice(*pGrafoNoPonderado, pArista.origen) && existeVertice(*pGrafoNoPonderado, pArista.destino);

    if (aristaValida)
    {
        pGrafoNoPonderado->aristas[pArista.origen][pArista.destino] = pArista.peso;
        printf("\n Arista: %d --> %d activada.\n", pArista.origen, pArista.destino);
        return;
    }

    printf("\nError al intentar insertar arista. Verifica que los nodos esten activos.");
}

void visualizarMatriz(tGrafoPonderado pGrafoNoPonderado)
{
    int i, j;

    for (i = 1; i <= N; i++)
    {
        for (j = 1; j <= N; j++)
        {

            tArista aristaActual = {.origen = i, .destino = j, .peso = pGrafoNoPonderado.aristas[i][j]};

            printf(" %0.2f", existeArista(pGrafoNoPonderado, aristaActual) != 0.0 ? aristaActual.peso : 0);
        }

        printf("\n");
    }
}

bool existeVertice(tGrafoPonderado pGrafoNoPonderado, tVertice pVertice)
{
    return pGrafoNoPonderado.vertices[pVertice];
}
bool existeArista(tGrafoPonderado pGrafoNoPonderado, tArista pArista)
{
    return pGrafoNoPonderado.aristas[pArista.origen][pArista.destino];
}

void menu()
{
    printf("\nSeleccione una opcion: \n");
    printf("1. Insertar vertice\n");
    printf("2. Insertar arista \n");
    printf("3. Visualizar matriz \n");
    printf("0. Salir \n");

    short opcion;

    scanf("%hd", &opcion);

    switch (opcion)
    {
    case 1:
    {
        tVertice vertice;

        printf("\n Ingrese el vertice (MAX. %d): ", N);
        scanf("%d", &vertice);

        insertarVertice(&grafo, vertice);
        menu();
        break;
    }

    case 2:
    {
        tArista arista;

        printf("\n Ingrese la arista de origen (MAX. %d): ", N);
        scanf("%d", &arista.origen);
        printf("\n Ingrese la arista de destino (MAX. %d): ", N);
        scanf("%d", &arista.destino);
        printf("\n Ingrese el peso de la arista (KG): ");
        scanf("%f", &arista.peso);

        insertarArista(&grafo, arista);
        menu();
        break;
    }
    case 3:
    {
        visualizarMatriz(grafo);
        menu();
        break;
    }

    case 0:
        break;
    }
}
