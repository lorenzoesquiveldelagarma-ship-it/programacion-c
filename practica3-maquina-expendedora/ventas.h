#ifndef VENTAS_H
#define VENTAS_H

#include "local.h"

void obtener_fecha_hora(char *fecha, char *hora);
void nombre_archivo_ventas(const char *fecha, char *nombre);
int registrar_venta(Venta **ventas, const char *nombre, long precio, const char *hora);
int guardar_ventas(const Venta *ventas, const char *fecha);
int cargar_ventas_dia(Venta **ventas, const char *fecha);
long calcular_total(const Venta *ventas);
void liberar_ventas(Venta **ventas);

#endif /* VENTAS_H */
