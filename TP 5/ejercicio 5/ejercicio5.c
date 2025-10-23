#include <stdio.h>
#include "lista.h"
#include <stdlib.h>

tListaNodosElementos listaElementos;

void menu();

int main()
{
    menu();
    return 0;
}
tElemento datosElemento()
{
    tElemento elemento;

    printf("Ingrese una ID: \n");
    scanf("%d", &elemento.id);

    printf("Ingrese una descripcion: \n");
    fflush(stdin);
    scanf(" %[^\n]", &elemento.descripcion);

    return elemento;
}

void menu()
{
    short opcion;
    printf("\nSeleccione una opcion\n");
    printf("1 - Insertar elemento\n");
    printf("2 - Visualizar elementos\n");
    printf("0 - Salir\n");

    fflush(stdin);
    scanf("%hd", &opcion);

    switch (opcion)
    {
    case 1:
    {

        tElemento elemento = datosElemento();
        insertarElemento(listaElementos, elemento);
        menu();
        break;
    }

    case 2:
    {
        visualizarElementos(listaElementos);
        menu();
        break;
    }

    case 0:
    {
        break;
    }
    }
}