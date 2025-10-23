/* . 
La registración a un evento de informática se realiza a través de la inscripción online mediante un
formulario web. Para ello se registran los datos de los inscriptos en una pila con los siguientes datos: DNI,
Nombre y Apellido, e-mail, Código de Categoría (01-Estudiantes 02-Profesionales 03-Público en general)
y Monto Abonado. El valor de la inscripción es de $200 para los estudiantes y $350 para profesionales y el
público en general, valor que se abona al momento de la inscripción (tener en cuenta esto al momento de
apilar inscriptos). Realizar las funciones necesarias para obtener:

a) la cantidad de Profesionales que se inscribieron al evento, y el porcentaje que representan sobre
el total de inscriptos
b) el monto recaudado de inscriptos de la categoría Estudiantes
c) el total recaudado en concepto de inscripciones

Tener en cuenta que se deben realizar las operaciones básicas necesarias para la manipulación de la pila con
punteros. 
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

typedef char tString[40];

typedef struct
{
    int dni;
    tString nombre;
    tString apellido;
    tString mail;
    short codCatego;
    int montoAbonado;
} tInscripto;

typedef struct Nodo
{
    tInscripto inscripto;
    struct Nodo *siguiente;
} tNodoInscripto;

typedef struct
{
    tNodoInscripto *cima;
    int longitud;
} tListaNodosInscriptos;

void inicializarLista();

bool listaVacia(tListaNodosInscriptos *);
tInscripto datosInscripto();
int cantidadInscripto();

void insertarInscripto(tInscripto);
void insertarPrimerInscripto(tInscripto);
void insertarInscriptoAdelante(tInscripto);
// void eliminarinscriptoAdelante();
void mostrarinscriptosConSobrepeso();
void menu();

void porentajeProfesionales();
void recaudacionTotal();
void recaudacionEstudiantes();

tListaNodosInscriptos *listaInscripto;

int main()
{
    listaInscripto = (tListaNodosInscriptos *)malloc(sizeof(tListaNodosInscriptos));
    inicializarLista(listaInscripto);
    menu();

    return 0;
}

void inicializarLista()
{
    listaInscripto->cima = NULL;
    listaInscripto->longitud = 0;
}

bool listaVacia(tListaNodosInscriptos *plistaInscripto)
{

    return (plistaInscripto->longitud == 0);
}

void insertarInscripto(tInscripto pInscripto)
{
    if (listaVacia(listaInscripto))
    {
        insertarPrimerInscripto(pInscripto);
    }
    else
    {
        insertarInscriptoAdelante(pInscripto);
    }
}

void insertarPrimerInscripto(tInscripto pInscripto)
{
    tNodoInscripto *nuevoNodo = (tNodoInscripto *)malloc(sizeof(tNodoInscripto));

    nuevoNodo->inscripto = pInscripto;

    nuevoNodo->siguiente = NULL;

    listaInscripto->cima = nuevoNodo;

    listaInscripto->longitud++;

    printf("*** inscripto insertada exitosamente *** \n");
}

void insertarInscriptoAdelante(tInscripto pInscripto)
{
    tNodoInscripto *nuevoNodo = (tNodoInscripto *)malloc(sizeof(tNodoInscripto));

    nuevoNodo->inscripto = pInscripto;

    nuevoNodo->siguiente = listaInscripto->cima;

    listaInscripto->cima = nuevoNodo;

    listaInscripto->longitud++;

    printf("*** inscripto insertada exitosamente *** \n");
}

void eliminarinscriptoAdelante()
{
    tNodoInscripto *nodoASup = listaInscripto->cima;

    if (nodoASup->siguiente == NULL)
    {
        listaInscripto->cima = NULL;
    }
    else
    {
        listaInscripto->cima = nodoASup->siguiente;
    }

    free(nodoASup);

    nodoASup = NULL;

    listaInscripto->longitud--;

    printf("\n*** inscripto eliminada exitosamente ***\n");
}

int cantidadInscripto()
{
    return listaInscripto->longitud;
}

tInscripto datosInscripto()
{
    tInscripto inscripto;

    printf("Ingrese su DNI: \n");
    scanf(" %d", &inscripto.dni);

    printf("Ingrese su nombre: \n");
    fflush(stdin);
    gets(inscripto.nombre);

    printf("Ingrese su apellido; \n");
    fflush(stdin);
    gets(inscripto.apellido);

    printf("Ingrese su mail; \n");
    fflush(stdin);
    gets(inscripto.mail);

    printf("Ingrese el codigo (1-Estudiantes 2-Profesionales 3-P�blico en general): \n");
    scanf("%d", &inscripto.codCatego);

    inscripto.montoAbonado = inscripto.codCatego == 1 ? 200 : 350;

    printf("Su monto a abonar es de $ %d", inscripto.montoAbonado);

    return inscripto;
}

void menu()
{
    char opcion;
    printf("\n\nSeleccione una opcion\n");
    printf("1 - insertar inscripto\n");
    printf("2 - Mostrar cantidad de Profesionales\n");
    printf("3 - Mostrar cantidad de recaudacion en estudiantes\n");
    printf("4 - Mostrar promedio de recaudacion total.\n");

    fflush(stdin);
    scanf(" %c", &opcion);

    switch (opcion)
    {
    case '1':
    {
        char continuar = 's';
        while (continuar == 's' || continuar == 'S')
        {

            tInscripto inscripto = datosInscripto();
            insertarInscripto(inscripto);
            printf("Desea continuar? S/N: ");
            scanf(" %c", &continuar);
        }
        menu();
        break;
    }

    case '2':
    {
        porentajeProfesionales();
        menu();
        break;
    }

    case '3':
    {
        recaudacionTotal();
        menu();
        break;
    }

    case '4':
    {
        recaudacionEstudiantes();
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

void porentajeProfesionales()
{
    tNodoInscripto *listaAux = (tNodoInscripto *)malloc(sizeof(tNodoInscripto));

    listaAux = listaInscripto->cima;

    int cantInscriptosProf = 0;
    int cantidadInscriptos = cantidadInscripto();

    while (listaAux != NULL)
    {
        if (listaAux->inscripto.codCatego == 2)
        {
            cantInscriptosProf++;
        }

        listaAux = listaAux->siguiente;
    }

    float porcentaje = (float)(cantInscriptosProf / cantidadInscriptos) * 100;

    printf("\n *** EL PORCENTAJE DE INSCRIPTOS PROFESIONALES ES DE %.2f ***", porcentaje);
}

void recaudacionTotal()
{
    tNodoInscripto *listaAux = (tNodoInscripto *)malloc(sizeof(tNodoInscripto));

    listaAux = listaInscripto->cima;

    int total = 0;

    while (listaAux != NULL)
    {
        total += listaAux->inscripto.montoAbonado;

        listaAux = listaAux->siguiente;
    }

    printf("\n *** EL TOTAL DEL MONTO RECAUDADO EN INSCRIPTOS ES DE $%d", total);
}

void recaudacionEstudiantes()
{
    tNodoInscripto *listaAux = (tNodoInscripto *)malloc(sizeof(tNodoInscripto));

    listaAux = listaInscripto->cima;

    int total = 0;

    while (listaAux != NULL)
    {
        if (listaAux->inscripto.codCatego == 1)
        {
            total += listaAux->inscripto.montoAbonado;
        }

        listaAux = listaAux->siguiente;
    }

    printf("\n *** EL TOTAL DEL MONTO RECAUDADO EN ESTUDIANTES INSCRIPTOS ES DE $%d", total);
}
