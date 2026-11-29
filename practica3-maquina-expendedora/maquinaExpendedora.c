/****************************************************************
 *								*
 * Archivo:	maquinaExpendedora.c				*
 * Descripcion: Codigo Fuente para implementar la maquina	*
 *		expendedora de estados finitos.			*
 *								*
 ****************************************************************/

/*************** ARCHIVOS DE INCLUSION ***************/ 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "tables.h"
#include "productos.h"
#include "caja.h"
#include "ventas.h"

/*************** PROTOTIPOS DE FUNCION ***************/ 
void initialise(void *datos);
void getevent(void *datos);
static int es_numerico(const char *str);

/*************** FUNCION PRINCIPAL ***************/ 
int main(void)
{
    EVENT event;
    int actx, auxx, outcome;

    initialise(&event);

    while (1) {
        getevent(&event);

        for ((actx = state_table[event.state].start);
             (action_table[actx].event != event.etype) && (actx < state_table[event.state].end);
             actx++)
            ;

        outcome = (*(action_table[actx].action))(&event);

        if (action_table[actx].moreacts == -1) {
            event.state = action_table[actx].nextstate;
        } else {
            auxx = action_table[actx].moreacts + outcome;
            while (auxx != -1) {
                outcome = (*(aux_table[auxx].action))(&event);
                if (aux_table[auxx].moreacts == -1) {
                    event.state = aux_table[auxx].nextstate;
                    auxx = -1;
                } else {
                    auxx = aux_table[auxx].moreacts + outcome;
                }
            }
        }
    }

    return 0;
}

//***************************************
//
// Esta función sirve para inicializar
// el programa. Cualquier valor que 
// queramos inicializar al principio del
// programa lo tenemos que inicializar aquí
//
void initialise(void *datos)
{
    EVENT *event = (EVENT *) datos;
    char hora[LONG_HORA];
    char pesos_caja[LONG_PESOS];
    char pesos_total[LONG_PESOS];

    event->state = MENU;
    event->seleccion = -1;
    event->ventas = NULL;
    event->caja = CAJA_INICIAL;
    event->monto = 0;
    event->cambio = 0;
    event->total = 0;
    event->args[0] = '\0';
    event->buf[0] = '\0';

    inicializar_productos(event->productos);
    obtener_fecha_hora(event->fecha, hora);
    cargar_ventas_dia(&event->ventas, event->fecha);
    event->total = calcular_total(event->ventas);

    formatear_pesos(event->caja, pesos_caja);
    formatear_pesos(event->total, pesos_total);

    printf("\nFecha: %s (Hora: %s)\n", event->fecha, hora);
    printf("Caja : %s\n", pesos_caja);
    if (event->total > 0)
        printf("Ventas previas: %s\n", pesos_total);

    mostrar_menu(event->productos);
}

//******************************************
//
// En esta función leemos las entradas (eventos)
// que recibimos en el programa
//
void getevent(void *datos)
{
    EVENT *event = (EVENT *) datos;
    char *p;
    size_t len;

    if (fgets(event->buf, BUFFER, stdin) == NULL)
        exit(0);

    /* Limpiar salto de linea */
    p = strchr(event->buf, '\n');
    if (p != NULL)
        *p = '\0';
    p = strchr(event->buf, '\r');
    if (p != NULL)
        *p = '\0';

    /* Quitar espacios al inicio */
    p = event->buf;
    while (isspace(*p))
        p++;

    strncpy(event->args, p, L_EVENT_ARGS - 1);
    event->args[L_EVENT_ARGS - 1] = '\0';

    /* Quitar espacios al final */
    len = strlen(event->args);
    while (len > 0 && isspace(event->args[len - 1])) {
        event->args[len - 1] = '\0';
        len--;
    }

    if (es_numerico(event->args)) {
        if (event->state == MENU)
            event->etype = E_OPCION;
        else if (event->state == ESPERA_PAGO)
            event->etype = E_MONTO;
        else
            event->etype = E_COMODIN;
    } else {
        event->etype = E_COMODIN;
    }
}

/* Verifica si la cadena tiene caracteres numericos y punto opcional */
static int es_numerico(const char *str)
{
    int puntos = 0;
    int digitos = 0;

    if (str == NULL || *str == '\0')
        return 0;

    while (*str) {
        if (*str == '.') {
            puntos++;
            if (puntos > 1)
                return 0;
        } else if (isdigit(*str)) {
            digitos++;
        } else {
            return 0;
        }
        str++;
    }

    return (digitos > 0);
}


/* FUNCIONES DE IMPLEMENTACION */

/* Valida que la opcion este entre 0 y 12 */
int validaOpcion(void *datos)
{
    EVENT *event = (EVENT *) datos;
    int opcion;

    if (!es_numerico(event->args))
        return 0;

    opcion = atoi(event->args);
    if (opcion < 0 || opcion > NUM_PRODUCTOS)
        return 0;

    if (opcion == 0)
        event->seleccion = -1;
    else
        event->seleccion = opcion - 1;

    return 1;
}

/* Opcion invalida: muestra mensaje y vuelve al menu */
int opcionInvalida(void *datos)
{
    EVENT *event = (EVENT *) datos;
    printf("\nOpción inválida\n");
    mostrar_menu(event->productos);
    return 0;
}

/* Revisa si se eligio la opcion de salir (0) */
int esSalir(void *datos)
{
    EVENT *event = (EVENT *) datos;
    return (event->seleccion == -1) ? 0 : 1;
}

/* Guarda las ventas del dia, muestra totales y termina */
int salir(void *datos)
{
    EVENT *event = (EVENT *) datos;
    char pesos_total[LONG_PESOS];
    char pesos_caja[LONG_PESOS];
    char archivo[LONG_ARCHIVO];

    guardar_ventas(event->ventas, event->fecha);
    event->total = calcular_total(event->ventas);
    nombre_archivo_ventas(event->fecha, archivo);

    formatear_pesos(event->total, pesos_total);
    formatear_pesos(event->caja, pesos_caja);

    printf("\n--- Cierre del dia ---\n");
    printf("Fecha: %s\n", event->fecha);
    printf("Total vendido : %s\n", pesos_total);
    printf("Dinero en caja: %s\n", pesos_caja);
    printf("Ventas guardadas en: %s\n", archivo);

    liberar_ventas(&event->ventas);
    exit(0);
    return 0;
}

/* Revisa si el producto seleccionado tiene piezas en existencia */
int hayExistencia(void *datos)
{
    EVENT *event = (EVENT *) datos;
    if (hay_existencia(event->productos, event->seleccion))
        return 0;
    return 1;
}

/* Muestra precio del producto y pide pago al usuario */
int pideMonto(void *datos)
{
    EVENT *event = (EVENT *) datos;
    Producto *p = &event->productos[event->seleccion];
    char pesos_precio[LONG_PESOS];

    formatear_pesos(p->precio, pesos_precio);
    printf("\nProducto: %s  Precio: %s\n", p->nombre, pesos_precio);
    printf("Ingrese el monto (o 0 para cancelar):\n");
    return 0;
}

/* Informa que el producto seleccionado esta agotado */
int agotado(void *datos)
{
    EVENT *event = (EVENT *) datos;
    printf("\nProducto agotado\n");
    event->seleccion = -1;
    mostrar_menu(event->productos);
    return 0;
}

/* Valida el monto ingresado y lo guarda en centavos */
int validaMonto(void *datos)
{
    EVENT *event = (EVENT *) datos;
    long centavos = 0;

    if (texto_a_centavos(event->args, &centavos) != 0)
        return 0;

    event->monto = centavos;
    return 1;
}

/* Informa que el monto es invalido y vuelve a pedir */
int montoInvalido(void *datos)
{
    printf("\nMonto inválido\n");
    printf("Ingrese el monto otra vez (o 0 para cancelar):\n");
    return 0;
}

/* Revisa si el monto ingresado fue 0 para cancelar */
int esCancelar(void *datos)
{
    EVENT *event = (EVENT *) datos;
    return (event->monto == 0) ? 0 : 1;
}

/* Cancela la compra actual y regresa al menu */
int cancelar(void *datos)
{
    EVENT *event = (EVENT *) datos;
    printf("\nCompra cancelada\n");
    event->seleccion = -1;
    event->monto = 0;
    mostrar_menu(event->productos);
    return 0;
}

/* Revisa si el monto ingresado cubre el precio */
int alcanzaMonto(void *datos)
{
    EVENT *event = (EVENT *) datos;
    long precio = event->productos[event->seleccion].precio;
    return (event->monto >= precio) ? 0 : 1;
}

/* Avisa que el dinero es insuficiente y cuanto falta */
int montoInsuficiente(void *datos)
{
    EVENT *event = (EVENT *) datos;
    long precio = event->productos[event->seleccion].precio;
    long falta = precio - event->monto;
    char pesos_falta[LONG_PESOS];

    formatear_pesos(falta, pesos_falta);
    printf("\nMonto insuficiente. Faltan %s\n", pesos_falta);
    printf("Ingrese el monto otra vez (o 0 para cancelar):\n");
    return 0;
}

/* Calcula el cambio y verifica si la caja tiene fondos suficientes */
int hayCambio(void *datos)
{
    EVENT *event = (EVENT *) datos;
    long precio = event->productos[event->seleccion].precio;

    event->cambio = calcular_cambio(event->monto, precio);
    if (hay_cambio(event->caja, event->cambio))
        return 0;
    return 1;
}

/* Entrega el producto, da cambio si aplica y registra la venta */
int vender(void *datos)
{
    EVENT *event = (EVENT *) datos;
    Producto *p = &event->productos[event->seleccion];
    char fecha_act[LONG_FECHA];
    char hora_act[LONG_HORA];
    char pesos_cambio[LONG_PESOS];

    descontar_existencia(event->productos, event->seleccion);
    actualizar_caja(&event->caja, event->monto, event->cambio);

    obtener_fecha_hora(fecha_act, hora_act);
    registrar_venta(&event->ventas, p->nombre, p->precio, hora_act);
    guardar_ventas(event->ventas, event->fecha);
    event->total = calcular_total(event->ventas);

    formatear_pesos(event->cambio, pesos_cambio);
    printf("\nEntregando producto: %s\n", p->nombre);
    if (event->cambio > 0)
        printf("Cambio: %s\n", pesos_cambio);

    event->seleccion = -1;
    event->monto = 0;
    event->cambio = 0;

    mostrar_menu(event->productos);
    return 0;
}

/* Informa que la caja no puede dar cambio y devuelve el dinero */
int sinCambio(void *datos)
{
    EVENT *event = (EVENT *) datos;
    char pesos_monto[LONG_PESOS];

    formatear_pesos(event->monto, pesos_monto);
    printf("\nNo hay cambio. Devolviendo monto: %s\n", pesos_monto);

    event->seleccion = -1;
    event->monto = 0;
    event->cambio = 0;

    mostrar_menu(event->productos);
    return 0;
}
