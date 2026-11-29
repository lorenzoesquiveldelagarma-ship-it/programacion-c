/*
 archivos.c - Parte de Pablo Oscar Perez Acosta
 Practica 2 - Programacion Aplicada - Otonio 2026
 Persistencia en archivo de texto y liberacion final de memoria.
 
 Formato de datos.txt (un registro por linea, campos separados por '|'):
   PRACTICA2|1
   A|IATA|nombre|estado|pais|anio
   V|IATA|vuelo|aerolinea|origen|destino|fecha_llegada|hora_llegada
 Primero van los aeropuertos y despues sus vuelos.
*/
 
#include "locales.h"
 
#define ARCHIVO      "datos.txt"
#define ARCHIVO_TMP  "datos.tmp"
#define CABECERA     "PRACTICA2|1"
#define MAX_LINEA    1024
#define MAX_CAMPOS   10
 
/* ---------- Guardado ---------- */
 
/* Escribe los vuelos en orden inverso para que, al cargar (insercion al
   inicio), la lista quede en el mismo orden. Regresa 0 si todo salio bien. */
static int escribirVuelos(FILE *f, const char *iata, const vuelo *v)
{
    if (v == NULL)
        return 0;
    if (escribirVuelos(f, iata, v->sig) != 0)
        return -1;
    if (fprintf(f, "V|%s|%s|%s|%s|%s|%s|%s\n", iata, v->info.vuelo,
                v->info.aerolinea, v->info.origen, v->info.destino,
                v->info.fecha_llegada, v->info.hora_llegada) < 0)
        return -1;
    return 0;
}

void guardarInformacion(aeropuerto *inicio)
{
    FILE *f;
    aeropuerto *a;
    int error = 0;
 
    f = fopen(ARCHIVO_TMP, "w");
    if (f == NULL) {
        printf("Error: no se pudo crear el archivo temporal. Datos no guardados.\n");
        return;
    }
    if (fprintf(f, "%s\n", CABECERA) < 0)
        error = 1;
 
    /* Aeropuertos: se recorre de la cola a la cabeza para conservar el orden */
    a = inicio;
    while (a != NULL && a->sig != NULL)
        a = a->sig;
    for (; a != NULL && !error; a = a->ant) {
        if (fprintf(f, "A|%s|%s|%s|%s|%d\n", a->info.iata, a->info.nombre,
                    a->info.estado, a->info.pais, a->info.anio) < 0)
            error = 1;
    }
    /* Vuelos de cada aeropuerto, con su IATA para reconstruir la relacion */
    for (a = inicio; a != NULL && !error; a = a->sig) {
        if (escribirVuelos(f, a->info.iata, a->vuelos) != 0)
            error = 1;
    }
    if (fflush(f) != 0 || ferror(f))
        error = 1;
    if (fclose(f) != 0)
        error = 1;
 
    if (error) {
        remove(ARCHIVO_TMP);
        printf("Error al escribir el archivo. Datos no guardados.\n");
        return;
    }
    /* En algunos sistemas rename no sobrescribe: se elimina el anterior antes */
    if (rename(ARCHIVO_TMP, ARCHIVO) != 0) {
        remove(ARCHIVO);
        if (rename(ARCHIVO_TMP, ARCHIVO) != 0) {
            printf("Error: no se pudo reemplazar %s. Datos en %s.\n", ARCHIVO, ARCHIVO_TMP);
            return;
        }
    }
    printf("Informacion guardada en %s.\n", ARCHIVO);
}

// Separa la linea por '|' conservando campos vacios. Regresa el numero de campos. 
static int separarCampos(char *linea, char *campos[], int max)
{
    int n = 0;
    char *p = linea;
 
    campos[n++] = p;
    while ((p = strchr(p, '|')) != NULL) {
        *p++ = '\0';
        if (n >= max)
            return -1;
        campos[n++] = p;
    }
    return n;
}

// Copia un campo a un destino de tamanio fijo; falla si esta vacio o no cabe 
static int copiarCampo(char *dest, size_t tam, const char *src)
{
    if (src[0] == '\0' || strlen(src) >= tam)
        return -1;
    strcpy(dest, src);
    return 0;
}
 
// Procesa una linea ya separada. Regresa 0 si es valida y se agrego. 
static int procesarLinea(aeropuerto **lista, char *campos[], int n)
{
    char *fin;
    long anio;
 
    if (strcmp(campos[0], "A") == 0) {
        datos_aeropuerto d;
        if (n != 6) return -1;
        if (copiarCampo(d.iata, sizeof d.iata, campos[1]) ||
            copiarCampo(d.nombre, sizeof d.nombre, campos[2]) ||
            copiarCampo(d.estado, sizeof d.estado, campos[3]) ||
            copiarCampo(d.pais, sizeof d.pais, campos[4]))
            return -1;
        anio = strtol(campos[5], &fin, 10);
        if (campos[5][0] == '\0' || *fin != '\0' || anio < 1 || anio > 9999)
            return -1;
        d.anio = (int)anio;
        if (buscarAeropuerto(*lista, d.iata) != NULL)
            return -1;                      /* IATA repetida */
        agregarAeropuerto(lista, d);
        return 0;
    }
    if (strcmp(campos[0], "V") == 0) {
        datos_vuelo d;
        aeropuerto *a;
        if (n != 8) return -1;
        a = buscarAeropuerto(*lista, campos[1]);
        if (a == NULL) return -1;           /* vuelo sin aeropuerto */
        if (copiarCampo(d.vuelo, sizeof d.vuelo, campos[2]) ||
            copiarCampo(d.aerolinea, sizeof d.aerolinea, campos[3]) ||
            copiarCampo(d.origen, sizeof d.origen, campos[4]) ||
            copiarCampo(d.destino, sizeof d.destino, campos[5]) ||
            copiarCampo(d.fecha_llegada, sizeof d.fecha_llegada, campos[6]) ||
            copiarCampo(d.hora_llegada, sizeof d.hora_llegada, campos[7]))
            return -1;
        if (buscarVuelo(a->vuelos, d.vuelo) != NULL)
            return -1;                      /* vuelo repetido */
        agregarVuelo(&a->vuelos, d);
        return buscarVuelo(a->vuelos, d.vuelo) != NULL ? 0 : -1;
    }
    return -1;
}

void cargarInformacion(aeropuerto **inicio)
{
    FILE *f = fopen(ARCHIVO, "r");
    aeropuerto *temporal = NULL;
    char linea[MAX_LINEA], *campos[MAX_CAMPOS];
    int numLinea = 1, error = 0, n;
    size_t len;
 
    if (f == NULL) {
        printf("No existe %s: el sistema inicia vacio.\n", ARCHIVO);
        return;
    }
    /* Cabecera y version */
    if (fgets(linea, sizeof linea, f) == NULL) {
        printf("Error: archivo vacio o ilegible. Datos no cargados.\n");
        fclose(f);
        return;
    }
    linea[strcspn(linea, "\r\n")] = '\0';
    if (strcmp(linea, CABECERA) != 0) {
        printf("Error: cabecera o version de archivo invalida. Datos no cargados.\n");
        fclose(f);
        return;
    }
 
    while (!error && fgets(linea, sizeof linea, f) != NULL) {
        numLinea++;
        len = strlen(linea);
        if (len > 0 && linea[len - 1] != '\n' && !feof(f)) {   /* linea demasiado larga */
            error = 1;
            break;
        }
        linea[strcspn(linea, "\r\n")] = '\0';
        if (linea[0] == '\0')
            continue;
        n = separarCampos(linea, campos, MAX_CAMPOS);
        if (n < 0 || procesarLinea(&temporal, campos, n) != 0)
            error = 1;
    }
    if (ferror(f)) {
        error = 1;
        numLinea = -1;
    }
    fclose(f);
 
    if (error) {
        if (numLinea > 0)
            printf("Error: registro invalido en la linea %d de %s. Datos no cargados.\n",
                   numLinea, ARCHIVO);
        else
            printf("Error de lectura en %s. Datos no cargados.\n", ARCHIVO);
        liberarEspacio(&temporal);
        return;
    }
    liberarEspacio(inicio);     /* normalmente estaba vacia */
    *inicio = temporal;
    printf("Informacion cargada desde %s.\n", ARCHIVO);
}

/* ---------- Liberacion ---------- */
 
void liberarEspacio(aeropuerto **inicio)
{
    aeropuerto *siguiente;
 
    while (*inicio != NULL) {
        siguiente = (*inicio)->sig;
        liberarVuelos(&(*inicio)->vuelos);
        free(*inicio);
        *inicio = siguiente;
    }
}