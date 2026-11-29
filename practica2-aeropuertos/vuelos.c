/*
 vuelos.c - Parte de Pablo Oscar Perez Acosta
 Practica 2 - Programacion Aplicada - Otonio 2026
 Manejo de la lista simple de vuelos de cada aeropuerto.
*/
 
#include "locales.h"
 
/* Muestra todos los campos de un vuelo */
static void imprimirVuelo(const vuelo *v)
{
    printf("  Vuelo:         %s\n", v->info.vuelo);
    printf("  Aerolinea:     %s\n", v->info.aerolinea);
    printf("  Origen:        %s\n", v->info.origen);
    printf("  Destino:       %s\n", v->info.destino);
    printf("  Fecha llegada: %s\n", v->info.fecha_llegada);
    printf("  Hora llegada:  %s\n", v->info.hora_llegada);
}

/* Agrega un vuelo al inicio de la lista. No permite numeros de vuelo repetidos. */
void agregarVuelo(vuelo **inicio, datos_vuelo info)
{
    vuelo *nuevo;
 
    if (info.vuelo[0] == '\0') {
        printf("Error: el numero de vuelo no puede estar vacio.\n");
        return;
    }
    if (buscarVuelo(*inicio, info.vuelo) != NULL) {
        printf("Error: el vuelo %s ya existe en este aeropuerto.\n", info.vuelo);
        return;
    }
    nuevo = (vuelo *)malloc(sizeof(vuelo));
    if (nuevo == NULL) {
        printf("Error: no hay memoria suficiente para el vuelo.\n");
        return;
    }
    nuevo->info = info;
    nuevo->sig = *inicio;
    *inicio = nuevo;
}

/* Regresa el nodo del vuelo con ese numero, o NULL si no existe */
vuelo *buscarVuelo(vuelo *inicio, char *num_vuelo)
{
    vuelo *actual = inicio;
 
    while (actual != NULL) {
        if (strcmp(actual->info.vuelo, num_vuelo) == 0)
            return actual;
        actual = actual->sig;
    }
    return NULL;
}

/* Muestra todos los vuelos de la lista */
void mostrarVuelos(vuelo *inicio)
{
    vuelo *actual = inicio;
    int n = 1;
 
    if (inicio == NULL) {
        printf("Aeropuerto sin vuelos relacionados.\n");
        return;
    }
    while (actual != NULL) {
        printf("Vuelo #%d\n", n++);
        imprimirVuelo(actual);
        actual = actual->sig;
    }
}

/* Borra el vuelo con ese numero de la lista */
void borrarVuelo(vuelo **inicio, char *num_vuelo)
{
    vuelo *anterior = NULL, *actual = *inicio;
 
    while (actual != NULL && strcmp(actual->info.vuelo, num_vuelo) != 0) {
        anterior = actual;
        actual = actual->sig;
    }
    if (actual == NULL) {
        printf("Vuelo %s no encontrado.\n", num_vuelo);
        return;
    }
    if (anterior == NULL)
        *inicio = actual->sig;
    else
        anterior->sig = actual->sig;
    free(actual);
    printf("Vuelo %s eliminado.\n", num_vuelo);
}

/* Busca un vuelo dentro de un aeropuerto y lo muestra.
   Distingue entre aeropuerto inexistente y vuelo inexistente. */
void buscarVueloEnAeropuerto(aeropuerto *inicio, char *iata, char *num_vuelo)
{
    aeropuerto *a = buscarAeropuerto(inicio, iata);
    vuelo *v;
 
    if (a == NULL) {
        printf("Aeropuerto %s no encontrado.\n", iata);
        return;
    }
    v = buscarVuelo(a->vuelos, num_vuelo);
    if (v == NULL) {
        printf("El vuelo %s no existe en el aeropuerto %s.\n", num_vuelo, iata);
        return;
    }
    printf("Vuelo encontrado en %s:\n", iata);
    imprimirVuelo(v);
}
 
/* Libera toda la lista de vuelos */
void liberarVuelos(vuelo **inicio)
{
    vuelo *siguiente;
 
    while (*inicio != NULL) {
        siguiente = (*inicio)->sig;
        free(*inicio);
        *inicio = siguiente;
    }
}
 