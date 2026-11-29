#ifndef PRODUCTOS_H
#define PRODUCTOS_H

#include "local.h"

void inicializar_productos(Producto productos[]);
void mostrar_menu(const Producto productos[]);
int hay_existencia(const Producto productos[], int indice);
int descontar_existencia(Producto productos[], int indice);

#endif /* PRODUCTOS_H */
