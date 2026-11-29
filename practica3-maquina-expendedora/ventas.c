#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "local.h"
#include "caja.h"
#include "ventas.h"

#define LINEA_LEN 128

/* Lee una linea del archivo de ventas con formato hora|producto|precio */
static int leer_linea_venta(char *linea, Venta **ventas)
{
    char *hora = linea;
    char *nombre, *precio_txt;
    long precio;

    nombre = strchr(hora, '|');
    if (nombre == NULL)
        return -1;
    *nombre++ = '\0';

    precio_txt = strchr(nombre, '|');
    if (precio_txt == NULL)
        return -1;
    *precio_txt++ = '\0';

    if (strlen(hora) == 0 || nombre[0] == '\0')
        return -1;

    if (texto_a_centavos(precio_txt, &precio) != 0)
        return -1;

    return registrar_venta(ventas, nombre, precio, hora);
}

void obtener_fecha_hora(char *fecha, char *hora)
{
    time_t ahora = time(NULL);
    struct tm *t = localtime(&ahora);

    if (t == NULL)
        return;

    strftime(fecha, LONG_FECHA, "%d-%m-%Y", t);
    strftime(hora,  LONG_HORA,  "%H:%M:%S", t);
}

void nombre_archivo_ventas(const char *fecha, char *nombre)
{
    strcpy(nombre, "ventas_");
    strcat(nombre, fecha);
    strcat(nombre, ".reg");
}

int registrar_venta(Venta **ventas, const char *nombre, long precio, const char *hora)
{
    Venta *nuevo, *actual;

    nuevo = (Venta *)malloc(sizeof(Venta));
    if (nuevo == NULL)
        return -1;

    strncpy(nuevo->nombre, nombre, LONG_NOMBRE - 1);
    nuevo->nombre[LONG_NOMBRE - 1] = '\0';
    strncpy(nuevo->hora, hora, LONG_HORA - 1);
    nuevo->hora[LONG_HORA - 1] = '\0';
    nuevo->precio = precio;
    nuevo->siguiente = NULL;

    if (*ventas == NULL) {
        *ventas = nuevo;
    } else {
        actual = *ventas;
        while (actual->siguiente != NULL)
            actual = actual->siguiente;
        actual->siguiente = nuevo;
    }
    return 0;
}

long calcular_total(const Venta *ventas)
{
    long total = 0;
    for (; ventas != NULL; ventas = ventas->siguiente)
        total += ventas->precio;
    return total;
}

void liberar_ventas(Venta **ventas)
{
    Venta *actual, *siguiente;

    if (ventas == NULL)
        return;

    actual = *ventas;
    while (actual != NULL) {
        siguiente = actual->siguiente;
        free(actual);
        actual = siguiente;
    }
    *ventas = NULL;
}

int guardar_ventas(const Venta *ventas, const char *fecha)
{
    char nombre[LONG_ARCHIVO];
    FILE *f;
    const Venta *v;
    long total;

    nombre_archivo_ventas(fecha, nombre);
    f = fopen(nombre, "w");
    if (f == NULL)
        return -1;

    fprintf(f, "VENTAS|%s\n", fecha);
    fprintf(f, "HORA|PRODUCTO|PRECIO\n");
    for (v = ventas; v != NULL; v = v->siguiente) {
        fprintf(f, "%s|%s|%ld.%02ld\n", v->hora, v->nombre,
                v->precio / 100, v->precio % 100);
    }
    total = calcular_total(ventas);
    fprintf(f, "TOTAL|%ld.%02ld\n", total / 100, total % 100);

    fclose(f);
    return 0;
}

int cargar_ventas_dia(Venta **ventas, const char *fecha)
{
    char nombre[LONG_ARCHIVO];
    char linea[LINEA_LEN];
    FILE *f;
    char *p;
    int estado = 0;

    liberar_ventas(ventas);
    nombre_archivo_ventas(fecha, nombre);

    f = fopen(nombre, "r");
    if (f == NULL)
        return 0;

    while (fgets(linea, sizeof(linea), f) != NULL) {
        p = strchr(linea, '\n');
        if (p != NULL)
            *p = '\0';
        p = strchr(linea, '\r');
        if (p != NULL)
            *p = '\0';

        if (linea[0] == '\0' ||
            strncmp(linea, "VENTAS|", 7) == 0 ||
            strncmp(linea, "HORA|", 5) == 0 ||
            strncmp(linea, "TOTAL|", 6) == 0)
            continue;

        estado = leer_linea_venta(linea, ventas);
        if (estado != 0)
            break;
    }

    fclose(f);

    if (estado != 0)
        liberar_ventas(ventas);

    return estado;
}
