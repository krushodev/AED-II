#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

typedef char tString[40];

typedef struct
{
    short codRanEdad;
    char codSexo;
    float peso;
    float altura;
    tString indiceIMC;
} tPersona;

typedef struct Nodo
{
    tPersona persona;
    struct Nodo *siguiente;
} tNodoPersona;

typedef struct
{
    tNodoPersona *inicio;
    tNodoPersona *fin;
    int longitud;
} tListaNodosPersonas;

bool listaVacia(tListaNodosPersonas *);
tPersona datosPersona();
float calculoIMC(float, float);
float promedio(int, float);
int cantidadPersonas();
float promedioPesoBajo();

void inicializarLista();

void insertarPersona(tPersona);
void insertarPrimeraPersona(tPersona);
void insertarPersonaAdelante(tPersona);
void insertarPersonaPorPos(tPersona, int);

void eliminarPersonaAdelante();
void eliminarPersonaPorPos(int);

void mostrarPersonasConSobrepeso();

void menu();

tListaNodosPersonas *listaPersonas;

int main()
{
    listaPersonas = (tListaNodosPersonas *)malloc(sizeof(tListaNodosPersonas));
    inicializarLista(listaPersonas);
    menu();

    return 0;
}

void inicializarLista()
{
    listaPersonas->inicio = NULL;
    listaPersonas->fin = NULL;
    listaPersonas->longitud = 0;
}

bool listaVacia(tListaNodosPersonas *pListaPersonas)
{

    return (pListaPersonas->longitud == 0);
}

void insertarPersona(tPersona pPersona)
{
    if (listaVacia(listaPersonas))
    {
        insertarPrimeraPersona(pPersona);
    }
    else
    {
        insertarPersonaAdelante(pPersona);
    }
}

void insertarPrimeraPersona(tPersona pPersona)
{
    tNodoPersona *nuevoNodo = (tNodoPersona *)malloc(sizeof(tNodoPersona));

    nuevoNodo->persona = pPersona;

    nuevoNodo->siguiente = NULL;

    listaPersonas->inicio = nuevoNodo;

    listaPersonas->fin = nuevoNodo;

    listaPersonas->longitud++;

    printf("*** Persona insertada exitosamente *** \n");
}

void insertarPersonaAdelante(tPersona pPersona)
{
    tNodoPersona *nuevoNodo = (tNodoPersona *)malloc(sizeof(tNodoPersona));

    nuevoNodo->persona = pPersona;

    nuevoNodo->siguiente = listaPersonas->inicio;

    listaPersonas->inicio = nuevoNodo;

    listaPersonas->longitud++;

    printf("*** Persona insertada exitosamente *** \n");
}

void eliminarPersonaAdelante()
{
    tNodoPersona *nodoASup = listaPersonas->inicio;

    if (nodoASup->siguiente == NULL)
    {
        listaPersonas->inicio = NULL;
        listaPersonas->fin == NULL;
    }
    else
    {
        listaPersonas->inicio = nodoASup->siguiente;
    }

    free(nodoASup);

    nodoASup = NULL;

    listaPersonas->longitud--;

    printf("\n*** Persona eliminada exitosamente ***\n");
}

void insertarPersonaPorPos(tPersona pPersona, int pPos)
{
    if (listaPersonas->longitud == 0)
    {
        insertarPrimeraPersona(pPersona);
    }

    if (pPos == 1)
    {
        insertarPersonaAdelante(pPersona);
    }
    else
    {
        if (pPos > listaPersonas->longitud)
        {
            printf("\nERROR: No puedes insertar una persona en esa posicion\n");

            return;
        }
        else
        {

            tNodoPersona *nuevoNodo, *listaAux = listaPersonas->inicio;

            int i;

            nuevoNodo = (tNodoPersona *)malloc(sizeof(tNodoPersona));

            for (i = 1; i < pPos; i++)
            {
                listaAux = listaAux->siguiente;
            }

            nuevoNodo->persona = pPersona;

            nuevoNodo->siguiente = listaAux->siguiente;

            listaAux->siguiente = nuevoNodo;

            listaPersonas->longitud++;

            printf("\n *** Persona agregada exitosamente en la pos: %d \n", pPos);
        }
    }
}
void eliminarPersonaPorPos(int pPos)
{

    if (pPos == 1)
    {
        eliminarPersonaAdelante();
    }
    else
    {
        if (pPos > listaPersonas->longitud)
        {
            printf("\nERROR: No puedes eliminar una perosna en esa posicion\n");

            return;
        }

        tNodoPersona *nodoASup, *listaAux = listaPersonas->inicio;

        int i;

        for (i = 1; i < pPos; i++)
        {
            listaAux = listaAux->siguiente;
        }

        nodoASup = listaAux->siguiente;

        if (nodoASup->siguiente == NULL)
        {
            listaAux->siguiente = NULL;
            listaPersonas->fin = listaAux;
        }
        else
        {
            listaAux->siguiente = nodoASup->siguiente;
        }

        listaPersonas->longitud--;

        free(nodoASup);

        nodoASup = NULL;

        printf("Persona eliminada exitosamente en la pos: %d\n", pPos);
    }
}

void mostrarPersonasConSobrepeso()
{
    tNodoPersona *listaAux = (tNodoPersona *)malloc(sizeof(tNodoPersona));

    listaAux = listaPersonas->inicio;

    printf("\nLISTA DE ENCUESTADOS CON SOBREPESO: \n\n");

    while (listaAux != NULL)
    {
        if (strcmp(listaAux->persona.indiceIMC, "Sobrepeso") == 0)
        {
            printf("\n - SEXO: %c | Categoria: %s\n", listaAux->persona.codSexo, listaAux->persona.indiceIMC);
        }

        listaAux = listaAux->siguiente;
    }
}

int cantidadPersonas()
{
    return listaPersonas->longitud;
}

float promedio(int cantidad, float total)
{
    return (cantidad / total);
}

tPersona datosPersona()
{
    tPersona persona;

    printf("Ingrese el sexo de la persona (M - Masculino | F - Femenino) \n");
    scanf(" %c", &persona.codSexo);

    persona.codSexo = tolower(persona.codSexo);

    printf("Ingrese el rango de edad de la persona (1 - Menor de 15 años | 2 - Entre 15 y 30 años | 3 - Mayor de 30 años) \n");
    scanf("%hd", &persona.codRanEdad);

    printf("Ingrese el peso de la persona\n ");
    scanf("%f", &persona.peso);

    printf("Ingrese la altura de la persona\n ");
    scanf("%f", &persona.altura);

    int imc = (int)calculoIMC(persona.peso, persona.altura);

    if (persona.codSexo == 'f')
    {
        switch (imc)
        {
        case 1 ... 19:
            strcpy(persona.indiceIMC, "Peso bajo");
            break;

        case 20 ... 24:
            strcpy(persona.indiceIMC, "Peso normal");
            break;

        case 25 ... 50:
            strcpy(persona.indiceIMC, "Sobrepeso");
            break;

        default:
            break;
        }
    }
    else
    {
        switch (imc)
        {
        case 1 ... 18:
            strcpy(persona.indiceIMC, "Peso bajo");
            break;

        case 19 ... 23:
            strcpy(persona.indiceIMC, "Peso normal");
            break;

        case 24 ... 50:
            strcpy(persona.indiceIMC, "Sobrepeso");
            break;

        default:
            break;
        }
    }

    return persona;
}

float promedioPesoBajo()
{
    int cantPesoBajo = 0;
    float totalPesos = 0;

    tNodoPersona *nuevoNodo, *listaAux = listaPersonas->inicio;
    while (listaAux != NULL)
    {
        if (listaAux->persona.codRanEdad == 1 && strcmp(listaAux->persona.indiceIMC, "Peso bajo") == 0)
        {
            cantPesoBajo++;
            totalPesos += listaAux->persona.peso;
        }
        listaAux = listaAux->siguiente;
    }
    return promedio(cantPesoBajo, totalPesos);
}

float calculoIMC(float pPeso, float pAltura)
{
    return (pPeso / (pAltura * pAltura));
}

void menu()
{
    char opcion;
    printf("\n\nSeleccione una opcion\n");
    printf("1 - Insertar persona\n");
    printf("2 - Insertar persona en una posicion\n");
    printf("3 - Eliminar persona\n");
    printf("4 - Eliminar persona en una posicion\n");
    printf("5 - Mostrar cantidad de personas\n");
    printf("6 - Mostrar cantidad de personas con sobrepeso\n");
    printf("7 - Mostrar promedio de pesos de las personas de peso bajo menores de 15 años.\n");

    fflush(stdin);
    scanf(" %c", &opcion);

    switch (opcion)
    {
    case '1':
    {
        char continuar = 's';
        while (continuar == 's' || continuar == 'S')
        {

            tPersona persona = datosPersona();
            insertarPersona(persona);
            printf("Desea continuar? S/N: ");
            scanf(" %c", &continuar);
        }
        menu();
        break;
    }

    case '2':
    {
        int pos;
        printf("Ingrese la posicion en la que quiere insertar la persona: ");
        scanf("%i", &pos);
        tPersona persona = datosPersona();
        insertarPersonaPorPos(persona, pos);
        menu();
        break;
    }

    case '3':
    {
        char continuar = 's';
        while (continuar == 's' || continuar == 'S')
        {

            eliminarPersonaAdelante();
            printf("Desea continuar? S/N: ");
            scanf(" %c", &continuar);
        }
        menu();
        break;
    }

    case '4':
    {
        int pos;
        printf("Ingrese la posicion en la que quiere eliminar la persona: ");
        scanf("%i", &pos);
        eliminarPersonaPorPos(pos);
        menu();
        break;
    }

    case '5':
    {
        int cantidad = cantidadPersonas();
        printf("\n *** HAY %d PERSONAS EN LA LISTA *** \n", cantidad);
        menu();
        break;
    }

    case '6':
    {
        mostrarPersonasConSobrepeso();
        menu();
        break;
    }

    case '7':
    {
        float promedio = promedioPesoBajo();

        printf("\n *** EL PROMEDIO ES: %0.2f *** \n", promedio);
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