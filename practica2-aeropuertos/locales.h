/*
definición de tipos y prototipos para la Práctica 2
Programación Aplicada - Otoño 2026
Sistema de Información de Aeropuertos y Vuelos
*/


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* 
Estructura para datos de un vuelo 
*/
typedef struct t_datos_vuelo {
    char vuelo[20];
    char aerolinea[50];
    char origen[50];
    char destino[50];
    char fecha_llegada[11];  // aaaa-mm-dd 
    char hora_llegada[10];   // hh:mm 
} datos_vuelo;

/* Nodo de la lista simple de vuelos */
typedef struct t_vuelo {
    datos_vuelo info;
    struct t_vuelo *sig;
} vuelo;

// Estructura para datos de un aeropuerto 
typedef struct t_datos_aeropuerto {
    char iata[10];
    char nombre[50];
    char estado[50];
    char pais[50];
    int anio;
} datos_aeropuerto;

// Nodo de la lista doblemente encadenada de aeropuertos
typedef struct t_aeropuerto {
    datos_aeropuerto info;
    vuelo *vuelos;
    struct t_aeropuerto *ant;
    struct t_aeropuerto *sig;
} aeropuerto;


// Prototipos de funciones


// Menú principal
int despliegaMenu(void);

// Funciones para Aeropuertos
void agregarAeropuerto(aeropuerto **inicio, datos_aeropuerto info);
aeropuerto *buscarAeropuerto(aeropuerto *inicio, char *iata);
void mostrarAeropuerto(aeropuerto *nodo);
void recorrerAeropuertos(aeropuerto *inicio, int adelante);
void borrarAeropuerto(aeropuerto **inicio, char *iata);

// Funciones para Vuelos
void agregarVuelo(vuelo **inicio, datos_vuelo info);
vuelo *buscarVuelo(vuelo *inicio, char *num_vuelo);
void mostrarVuelos(vuelo *inicio);
void borrarVuelo(vuelo **inicio, char *num_vuelo);
void buscarVueloEnAeropuerto(aeropuerto *inicio, char *iata, char *num_vuelo);
void liberarVuelos(vuelo **inicio);

/* Funciones de persistencia y memoria (archivos.c) */
void guardarInformacion(aeropuerto *inicio);
void cargarInformacion(aeropuerto **inicio);
void liberarEspacio(aeropuerto **inicio);

// Funciones de validacion y captura
int validar_fecha(const char *fecha);
int validar_hora(const char *hora);
int validar_iata(const char *iata);
void normalizar_iata(char *iata);
int leer_cadena(char *destino, int tam, const char *mensaje);
int leer_entero(const char *mensaje, int min, int max);

