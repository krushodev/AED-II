#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef char tString[40];

typedef struct
{
    int libreta;
    tString nombre;
} tAlumno;

typedef struct Nodo
{
    tAlumno alumno;
    struct Nodo *siguiente;
} tNodoAlumno;

typedef struct
{
    tNodoAlumno *inicio;
    tNodoAlumno *fin;
    int longitud;
} tListaNodosAlumnos;

void inicializarLista();
bool listaVacia(tListaNodosAlumnos *);
void insertarAlumno(tAlumno);
void insertarPrimerAlumno(tAlumno);
void insertarAlumnoAdelante(tAlumno);
void eliminarAlumnoAdelante();
void insertarAlumnoPorPos(tAlumno, int);
void eliminarAlumnoPorPos(int);
void mostrarAlumnos();
int cantidadAlumnos();
tAlumno datosAlumno();
void menu();

tListaNodosAlumnos *listaAlumnos;

int main()
{
    listaAlumnos = (tListaNodosAlumnos *)malloc(sizeof(tListaNodosAlumnos));
    inicializarLista(listaAlumnos);
    menu();

    return 0;
}

void inicializarLista()
{
    listaAlumnos->inicio = NULL;
    listaAlumnos->fin = NULL;
    listaAlumnos->longitud = 0;
}

bool listaVacia(tListaNodosAlumnos *plistaAlumnos)
{

    return (plistaAlumnos->longitud == 0);
}

void insertarAlumno(tAlumno pAlumno)
{
    if (listaVacia(listaAlumnos))
    {
        insertarPrimerAlumno(pAlumno);
    }
    else
    {
        insertarAlumnoAdelante(pAlumno);
    }
}

void insertarPrimerAlumno(tAlumno pAlumno)
{
    tNodoAlumno *nuevoNodo = (tNodoAlumno *)malloc(sizeof(tNodoAlumno));

    nuevoNodo->alumno = pAlumno;

    nuevoNodo->siguiente = NULL;

    listaAlumnos->inicio = nuevoNodo;

    listaAlumnos->fin = nuevoNodo;

    listaAlumnos->longitud++;

    printf("*** Alumno insertado exitosamente *** \n");
}

void insertarAlumnoAdelante(tAlumno pAlumno)
{
    tNodoAlumno *nuevoNodo = (tNodoAlumno *)malloc(sizeof(tNodoAlumno));

    nuevoNodo->alumno = pAlumno;

    nuevoNodo->siguiente = listaAlumnos->inicio;

    listaAlumnos->inicio = nuevoNodo;

    listaAlumnos->longitud++;

    printf("*** Alumno insertado exitosamente *** \n");
}

void eliminarAlumnoAdelante()
{
    tNodoAlumno *nodoASup = listaAlumnos->inicio;

    if (nodoASup->siguiente == NULL)
    {
        listaAlumnos->inicio = NULL;
        listaAlumnos->fin == NULL;
    }
    else
    {
        listaAlumnos->inicio = nodoASup->siguiente;
    }

    free(nodoASup);

    nodoASup = NULL;

    listaAlumnos->longitud--;

    printf("\n*** Alumno eliminado exitosamente ***\n");
}

void insertarAlumnoPorPos(tAlumno pAlumno, int pPos)
{
    if (listaAlumnos->longitud == 0)
    {
        insertarPrimerAlumno(pAlumno);
    }

    if (pPos == 1)
    {
        insertarAlumnoAdelante(pAlumno);
    }
    else
    {
        if (pPos > listaAlumnos->longitud)
        {
            printf("\nERROR: No puedes insertar un alumno en esa posicion\n");

            return;
        }
        else
        {

            tNodoAlumno *nuevoNodo, *listaAux = listaAlumnos->inicio;

            int i;

            nuevoNodo = (tNodoAlumno *)malloc(sizeof(tNodoAlumno));

            for (i = 1; i < pPos; i++)
            {
                listaAux = listaAux->siguiente;
            }

            nuevoNodo->alumno = pAlumno;

            nuevoNodo->siguiente = listaAux->siguiente;

            listaAux->siguiente = nuevoNodo;

            listaAlumnos->longitud++;

            printf("\n *** Alumno agregado exitosamente en la pos: %d \n", pPos);
        }
    }
}
void eliminarAlumnoPorPos(int pPos)
{

    if (pPos == 1)
    {
        eliminarAlumnoAdelante();
    }
    else
    {
        if (pPos > listaAlumnos->longitud)
        {
            printf("\nERROR: No puedes eliminar un alumno en esa posicion\n");

            return;
        }

        tNodoAlumno *nodoASup, *listaAux = listaAlumnos->inicio;

        int i;

        for (i = 1; i < pPos; i++)
        {
            listaAux = listaAux->siguiente;
        }

        nodoASup = listaAux->siguiente;

        if (nodoASup->siguiente == NULL)
        {
            listaAux->siguiente = NULL;
            listaAlumnos->fin = listaAux;
        }
        else
        {
            listaAux->siguiente = nodoASup->siguiente;
        }

        listaAlumnos->longitud--;

        free(nodoASup);

        nodoASup = NULL;

        printf("Alumno eliminado exitosamente en la pos: %d\n", pPos);
    }
}

void mostrarAlumnos()
{
    tNodoAlumno *listaAux = (tNodoAlumno *)malloc(sizeof(tNodoAlumno));

    listaAux = listaAlumnos->inicio;

    printf("\nLISTA DE ALUMNOS: \n\n");

    while (listaAux != NULL)
    {
        printf("\n - Nombre: %s | Libreta: %d \n", listaAux->alumno.nombre, listaAux->alumno.libreta);
        listaAux = listaAux->siguiente;
    }
}

void mostrarCantidadAlumnos()
{
    return listaAlumnos->longitud;
}

tAlumno datosAlumno()
{
    tAlumno alumno;
    printf("Ingrese el nombre del alumno \n");
    scanf(" %s", alumno.nombre);
    printf("Ingrese la libreta del alumno\n ");
    scanf(" %d", &alumno.libreta);

    return alumno;
}

void menu()
{
    char opcion;
    printf("\n\nSeleccione una opcion\n");
    printf("1 - Insertar alumno\n");
    printf("2 - Insertar alumno en una posicion\n");
    printf("3 - Eliminar alumno\n");
    printf("4 - Eliminar alumno en una posicion\n");
    printf("5 - Mostrar alumnos\n");
    printf("6 - Mostrar cantidad de alumnos\n");
    fflush(stdin);
    scanf(" %c", &opcion);

    switch (opcion)
    {
    case '1':
    {
        char continuar = 's';
        while (continuar == 's' || continuar == 'S')
        {

            tAlumno alumno = datosAlumno();
            insertarAlumno(alumno);
            printf("Desea continuar? S/N: ");
            scanf(" %c", &continuar);
        }
        menu();
        break;
    }

    case '2':
    {
        int pos;
        printf("Ingrese la posicion en la que quiere insertar el alumno: ");
        scanf("%i", &pos);
        tAlumno alumno = datosAlumno();
        insertarAlumnoPorPos(alumno, pos);
        menu();
        break;
    }

    case '3':
    {
        char continuar = 's';
        while (continuar == 's' || continuar == 'S')
        {

            eliminarAlumnoAdelante();
            printf("Desea continuar? S/N: ");
            scanf(" %c", &continuar);
        }
        menu();
        break;
    }

    case '4':
    {
        int pos;
        printf("Ingrese la posicion en la que quiere eliminar el alumno: ");
        scanf("%i", &pos);
        eliminarAlumnoPorPos(pos);
        menu();
        break;
    }

    case '5':
    {
        mostrarAlumnos(listaAlumnos);
        menu();
        break;
    }

    case '6':
    {
        int cantidad = cantidadAlumnos();

        printf("\n *** HAY %d ALUMNOS EN LA LISTA *** \n", cantidad);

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