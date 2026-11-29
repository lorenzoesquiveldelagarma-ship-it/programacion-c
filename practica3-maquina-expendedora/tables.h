#ifndef TABLES_H
#define TABLES_H

/************************************************************************
 *									*
 * Archivo:	tables.h						*
 * Descripcion: Tablas para la maquina de estados y funciones externas	*
 *		Aqui se definen todas las tablas que se utilizan	*
 *		en el programa						*
 *									*
 ************************************************************************/

/*************** ARCHIVOS DE INCLUSION ***************/ 
#include <stdio.h>
#include "local.h"

/*************** FUNCIONES EXTERNAS *********************
 * En esta seccion se declaran los encabezados de 	*
 * todas las funciones que se utilizan en las     	*
 * tablas del programa. Todas las funciones deben 	*
 * ser de tipo entero y deben recibir como parametros	*
 * un apuntador de tipo void que permite que reciban    *
 * cualquier valor como parámetro			*
 ********************************************************/ 
extern int validaOpcion(void *datos);
extern int opcionInvalida(void *datos);
extern int esSalir(void *datos);
extern int salir(void *datos);
extern int hayExistencia(void *datos);
extern int pideMonto(void *datos);
extern int agotado(void *datos);

extern int validaMonto(void *datos);
extern int montoInvalido(void *datos);
extern int esCancelar(void *datos);
extern int cancelar(void *datos);
extern int alcanzaMonto(void *datos);
extern int montoInsuficiente(void *datos);
extern int hayCambio(void *datos);
extern int vender(void *datos);
extern int sinCambio(void *datos);

/******************** TABLAS ********************
 * En esta seccion se declaran las tablas	*
 * que se van a usar en el programa		*
 ************************************************/ 

/*************** TABLA DE ACCION ***************/  
ACTION_TAB action_table[] = {
    /* Estado MENU */
    { E_OPCION,   validaOpcion,    0,        -1 },
    { E_COMODIN,  opcionInvalida, -1,        MENU },

    /* Estado ESPERA_PAGO */
    { E_MONTO,    validaMonto,     6,        -1 },
    { E_COMODIN,  montoInvalido,  -1,        ESPERA_PAGO }
};

/*************** TABLA AUXILIAR ***************/  
AUX_TAB aux_table[] = {
    /* Decisiones de MENU */
    { opcionInvalida,    -1,       MENU },         /* 0: opcion invalida */
    { esSalir,            2,       -1 },           /* 1: valida -> revisa si sale */
    { salir,             -1,       MENU },         /* 2: si sale */
    { hayExistencia,      4,       -1 },           /* 3: no sale -> revisa existencia */
    { pideMonto,         -1,       ESPERA_PAGO },  /* 4: si hay existencia */
    { agotado,           -1,       MENU },         /* 5: no hay existencia */

    /* Decisiones de ESPERA_PAGO */
    { montoInvalido,     -1,       ESPERA_PAGO },  /* 6: monto invalido */
    { esCancelar,         8,       -1 },           /* 7: valido -> revisa si cancela */
    { cancelar,          -1,       MENU },         /* 8: si cancela */
    { alcanzaMonto,      10,       -1 },           /* 9: no cancela -> revisa monto */
    { hayCambio,         12,       -1 },           /* 10: si alcanza -> revisa cambio */
    { montoInsuficiente, -1,       ESPERA_PAGO },  /* 11: no alcanza */
    { vender,            -1,       MENU },         /* 12: si hay cambio -> realiza venta */
    { sinCambio,         -1,       MENU }          /* 13: no hay cambio */
};

/*************** TABLA DE ESTADOS ***************/  
STATE_TAB state_table[] = {
    /* estado      inicio   fin */
    { MENU,         0,       1 },
    { ESPERA_PAGO,  2,       3 }
};

#endif /* TABLES_H */
