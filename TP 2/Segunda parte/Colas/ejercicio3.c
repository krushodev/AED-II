/*3. Se requiere gestionar la asignación de documentos que se envían a una impresora. Los documentos se
imprimen a medida que van llegando, y salen de la cola de impresión una vez impresos. Los datos que se
requieren para el procesamiento de la impresión de los documentos son: IP de la PC que envía el
documento, Nombre del documento, Tipo de documento (01. docx - 02.pdf - 03.jpg - 04.png - 05.xlsx),
tamaño en bytes. Se solicita realizar las funciones necesarias para que la impresora emita los siguientes
informes:
a) La cantidad de documentos de formato de imágenes que se encuentran en cola de impresión.
b) El tamaño total de todos los documentos que se encuentran en cola de impresión (expresado en
megabytes).
c) El próximo documento a ser impreso.*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_CAD 25

/* Declaración de tipos de datos personalizados */
typedef char tString[MAX_CAD];

typedef struct{
	long tamanoBytes;	
	long ip;
	tString nombre;
	short tipoDoc;
}tDocumento;

typedef struct nodo{
	tDocumento documento;
	struct nodo* siguiente;
}tNodoDocumento;

typedef struct {
	tNodoDocumento* principio;
	tNodoDocumento* final;
}tColaDocumentos;

/* Declaración de prototipos de funciones */
void inicializarCola();
bool colaVacia(tColaDocumentos);
void agregarDocumento(tDocumento);
void quitarDocumento();
void mostrarDocsFormatoImagen(tColaDocumentos pdocumentoss);
void mostrarTamanoDocs(tColaDocumentos pdocumentoss);
void mostrarDocumentoAImprimir(tColaDocumentos);
void menu();

tDocumento insertarDatosDocumento();

/* Declaración de variables globales */
tColaDocumentos documentos; // cola de documentos

/* Función principal */
int main() {
	inicializarCola();
	menu();
	return 0;
}

/* Implementación de funciones */
void inicializarCola(){
	// Inicializar ambos punteros
	documentos.principio = NULL;
	documentos.final = NULL;
	printf("Sistema de doccumentos a inicializado ...\n");
}

bool colaVacia(tColaDocumentos pdocumentos) {
	// consideramos que la cola está vacía si ambos punteros son nulos
	return (documentos.principio == NULL && documentos.final == NULL);
}

void agregarDocumento(tDocumento pDocumento) {
	/* Crear un nodo y asignar memoria */
	tNodoDocumento* nuevoNodo = (tNodoDocumento*) malloc(sizeof(tNodoDocumento));
	
	// Asignar los datos al componente de datos
	nuevoNodo->documento = pDocumento;
	
	// Indicar que el nuevo nodo no apunta a ningún otro nodo porque es el último
	nuevoNodo->siguiente = NULL;
	
	if(colaVacia(documentos)) {
		/* se inserta el primer elemento */
		// Indicar que ambos punteros contienen la direccíón del nuevo nodo
		documentos.principio = nuevoNodo;
		documentos.final = nuevoNodo;		
	}else{
		/* ya hay elementos, se inserta uno nuevo por el final */
		// Indicar que al campo siguiente del puntero final le sigue el nuevo nodo
		documentos.final->siguiente = nuevoNodo;
		
		// Indicar que el puntero final contiene la dirección del nuevo nodo
		documentos.final = nuevoNodo;
	}
	printf("Elemento insertado!\n");
}

void quitarDocumento() {
	if(colaVacia(documentos)) {
		printf("\nNo hay documentos para imprimir\n");	
	}else{
		/* 	Utilizar un nodo auxiliar para guardar la dirección del nodo 
			del principio */
		tNodoDocumento* docSuprimir = documentos.principio;
		
		/* verificar si la cola es unitaria */
		if(documentos.principio == documentos.final){
			/* 	Estamos borrando el último nodo por lo tanto
				se debe inicializar la cola, 
				es decir ambos punteros tienen que ser nulos */
				inicializarCola();			
		}else{
			/* 	hay más nodos, solo hay actualizar el puntero del principio 
				para que salte al siguiente nodo, es decir que tenga 
				la dirección del siguiente de nodo a suprimir  */
			documentos.principio = docSuprimir->siguiente; 
		}
		
		printf("\nDocumento impreso: %s\n",
				docSuprimir->documento.nombre);	
		
		// liberar la memoria de nodo a suprimir	
		free(docSuprimir);
		
		// hacer que el apunte a null
		docSuprimir = NULL;
	}
}


tDocumento insertarDatosDocumento() {
	tDocumento datosDoc;

	
	printf("Ingrese los datos IP: \n");
	scanf("%ld", &datosDoc.ip);
	printf("Ingrese nombre del documento: ");
	fflush(stdin);
	gets(datosDoc.nombre);
	printf("Tipo de documento (01. docx - 02.pdf - 03.jpg - 04.png - 05.xlsx): ");
	scanf("%hd", &datosDoc.tipoDoc);
	printf("Tamaño de bytes: ");
	scanf("%ld", &datosDoc.tamanoBytes);

	
	return datosDoc;
}


void mostrarDocsFormatoImagen(tColaDocumentos pDocumentos) {
	if(colaVacia(pDocumentos)){
		printf("\nNo hay documentos en espera\n");	
	}else{
		// utilizar un puntero auxiliar que arranque por el 'principio' de la cola
		tNodoDocumento* colaAux = pDocumentos.principio;
		
		int cantDocs = 0;
		
		while(colaAux != NULL){
			if (colaAux->documento.tipoDoc == 3 || colaAux->documento.tipoDoc == 4) {
				cantDocs++;
			}
			
			// pasar al siguiente nodo de la lista que se está recorriendo
			colaAux = colaAux->siguiente;
		}
		
		printf("\n HAY %d documentos formato imagen\n", cantDocs);
		
	}
}

void mostrarTamanoDocs(tColaDocumentos pDocumentos) {

if(colaVacia(pDocumentos)){
		printf("\nNo hay documentos en espera\n");	
	}else{
		// utilizar un puntero auxiliar que arranque por el 'principio' de la cola
		tNodoDocumento* colaAux = pDocumentos.principio;
		
		int tamanoTotal = 0;
		
		while(colaAux != NULL){
			tamanoTotal += colaAux->documento.tamanoBytes;
			
			// pasar al siguiente nodo de la lista que se está recorriendo
			colaAux = colaAux->siguiente;
		}
		
		
		float resultado = (float)tamanoTotal / (1024 * 1024);
		
		printf("\n EL TAMANO TOTAL DE LOS DOCUMENTOS EN MB ES: %.2f\n", resultado);
		
	}

}


void mostrarDocumentoAImprimir(tColaDocumentos documentos) {
	tNodoDocumento *nodoAux = documentos.principio;
	
	
	printf("\nDOCUMENTO A IMPRIMIR: \n");
	
	printf("IP: %ld \n", nodoAux->documento.ip);
	printf("NOMBRE: %s \n", nodoAux->documento.nombre);
	printf("TAMANO: %ld \n", nodoAux->documento.tamanoBytes);
	printf("TIPO: %hd \n", nodoAux->documento.tipoDoc);
	
}

void menu() {
	int opcion;
	
	printf("\nSeleccione una opcion:\n\t1-Insertar\t2-quitar ");
	printf("\n\t3-cola vacia? \t4-Visualizar documento a imprimir ");
	printf("\n\t5-Cantidad de documentos formato imaeen \t6-Tamaño total de documentos en MB \t0-salir:  ");	
	fflush(stdin);
	scanf("%d", &opcion);
	
	switch(opcion) {
		case 1:  {	
					tDocumento datosDoc = insertarDatosDocumento();
									
					agregarDocumento(datosDoc);
					menu();
					break;
		}
		case 2: {
					quitarDocumento();
					menu();
					break;
		}		
		case 3: { 
					printf("\n\tEsta vacia? %s\n", 
							colaVacia(documentos) == true ? "si" : "no");
					menu();	
					break;
		}
		case 4: {
					mostrarDocumentoAImprimir(documentos);	
					menu();	
					break;
		}
		case 5: {
				    mostrarDocsFormatoImagen(documentos);
					menu();
					break;
		}
		
		case 6: {
					mostrarTamanoDocs(documentos);
					menu();
					break;
		}
	
		default: {
			printf("Salir\n");
					break;
		} 	
	}
}
 
