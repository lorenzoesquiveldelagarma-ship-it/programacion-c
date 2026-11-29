//Lorenzo Esquivel de la Garma


#include "locales.h"



aeropuerto *buscarAeropuerto(aeropuerto *inicio, char *iata)
{
    aeropuerto *actual = inicio;

    while (actual != NULL) {
        if (strcasecmp(actual->info.iata, iata) == 0)
            return actual;
        actual = actual->sig;
    }
    return NULL;
}

//Insertar Aeropuerto
void agregarAeropuerto(aeropuerto **inicio, datos_aeropuerto info)
{
    aeropuerto *nuevo = (aeropuerto *)malloc(sizeof(aeropuerto));

    if (nuevo == NULL) {
        printf("Error: no hay memoria suficiente para el aeropuerto.\n");
        return;
    }

    nuevo->info = info;
    nuevo->vuelos = NULL;
    nuevo->ant = NULL;
    nuevo->sig = *inicio;

    if (*inicio != NULL)
        (*inicio)->ant = nuevo;

    *inicio = nuevo;
}

/* Muestra los datos de un aeropuerto y su lista de vuelos */
void mostrarAeropuerto(aeropuerto *nodo)
{
    if (nodo == NULL) {
        printf("Aeropuerto no encontrado.\n");
        return;
    }

    printf("\n--- Aeropuerto %s ---\n", nodo->info.iata);
    printf("Nombre: %s\n", nodo->info.nombre);
    printf("Estado: %s\n", nodo->info.estado);
    printf("Pais:   %s\n", nodo->info.pais);
    printf("Anio:   %d\n", nodo->info.anio);
    printf("Vuelos:\n");
    mostrarVuelos(nodo->vuelos);
}

/* Recorre la lista de aeropuertos hacia adelante o hacia atras */
void recorrerAeropuertos(aeropuerto *inicio, int adelante)
{
    aeropuerto *actual = inicio;

    if (actual == NULL) {
        printf("No hay aeropuertos registrados.\n");
        return;
    }

    if (!adelante) {
        while (actual->sig != NULL)
            actual = actual->sig;
    }

    while (actual != NULL) {
        printf("[%s] %s (%s, %s) - Inaugurado: %d\n",
               actual->info.iata, actual->info.nombre,
               actual->info.estado, actual->info.pais, actual->info.anio);
        actual = adelante ? actual->sig : actual->ant;
    }
}

/* Elimina un aeropuerto y todos los vuelos asociados */
void borrarAeropuerto(aeropuerto **inicio, char *iata)
{
    aeropuerto *actual = buscarAeropuerto(*inicio, iata);

    if (actual == NULL) {
        printf("Aeropuerto %s no encontrado.\n", iata);
        return;
    }

    if (actual->ant != NULL)
        actual->ant->sig = actual->sig;
    else
        *inicio = actual->sig;

    if (actual->sig != NULL)
        actual->sig->ant = actual->ant;

    liberarVuelos(&actual->vuelos);
    free(actual);
    printf("Aeropuerto %s y sus vuelos eliminados.\n", iata);
}
