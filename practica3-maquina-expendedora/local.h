#ifndef LOCAL_H
#define LOCAL_H

/****************************************************************
 *								*
 * Archivo:	local.h						*
 * Descripcion: Archivo de encabezado para maquina de estados	*
 *		Aqui se definen todos los tipos de datos y 	*
 *		constantes que se utilizan en el programa	*
 *								*
 ****************************************************************/

/******************* CONSTANTES *******************
 * En esta seccion se declaran todas las 	  *
 * las constantes que se necesiten en el programa *
 **************************************************/ 
#define BUFFER              128
#define L_EVENT_ARGS        21

#define NUM_PRODUCTOS       12
#define EXISTENCIA_INICIAL  10
#define CAJA_INICIAL        10000
#define LONG_NOMBRE         32
#define LONG_FECHA          11
#define LONG_HORA           9
#define LONG_ARCHIVO        64
#define LONG_PESOS          24

/****************** ESTRUCTURAS *****************
 * En esta seccion se declaran todas las	*
 * estructuras que se necesiten en el programa	*
 ************************************************/ 

struct Producto {
    char nombre[LONG_NOMBRE];
    long precio;
    int existencia;
};
typedef struct Producto Producto;

struct Venta {
    char nombre[LONG_NOMBRE];
    long precio;
    char hora[LONG_HORA];
    struct Venta *siguiente;
};
typedef struct Venta Venta;

struct event_s {
    int etype;
    char args[L_EVENT_ARGS];
    int state;
    char buf[BUFFER];
    Producto productos[NUM_PRODUCTOS];
    long caja;
    int seleccion;
    long monto;
    long cambio;
    char fecha[LONG_FECHA];
    Venta *ventas;
    long total;
};
typedef struct event_s EVENT;

struct aux_table_s {
    int (*action)(void *datos);
    int moreacts;
    int nextstate;
};
typedef struct aux_table_s AUX_TAB;

struct action_tab_s {
    int event;
    int (*action)(void *datos);
    int moreacts;
    int nextstate;
};
typedef struct action_tab_s ACTION_TAB;

struct state_tab_s {
    int state;
    int start;
    int end;
};
typedef struct state_tab_s STATE_TAB;

/********************* EVENTOS *******************
 * En esta seccion se declaran como constantes	 *
 * los eventos (entradas) que recibe el programa *
 *************************************************/ 
#define E_OPCION      0
#define E_MONTO       1
#define E_COMODIN    -1

/********************* ESTADOS ******************
 * En esta seccion se declaran como constantes	*
 * los estados de que consta el programa 	*
 ************************************************/ 
#define MENU          0
#define ESPERA_PAGO   1

#endif /* LOCAL_H */
