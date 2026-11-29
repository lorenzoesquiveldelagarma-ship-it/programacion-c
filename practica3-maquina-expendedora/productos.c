#include <stdio.h>
#include <string.h>
#include "local.h"
#include "productos.h"
#include "caja.h"

void inicializar_productos(Producto productos[])
{
    const char *nombres[NUM_PRODUCTOS] = {
        "Donas Bimbo", "Barritas de Fresa", "Barritas de Piña",
        "Empanadas de Fresa", "Chiclets Adams", "Cacahuates japoneses",
        "Pingüinos", "Submarinos", "Chocorroles", "Gansito",
        "Papas adobadas", "Papas fritas"
    };
    long precios[NUM_PRODUCTOS] = {
        850, 600, 600, 1200, 550, 800, 900, 800, 1000, 800, 1500, 1500
    };
    int i;

    for (i = 0; i < NUM_PRODUCTOS; i++) {
        strncpy(productos[i].nombre, nombres[i], LONG_NOMBRE - 1);
        productos[i].nombre[LONG_NOMBRE - 1] = '\0';
        productos[i].precio = precios[i];
        productos[i].existencia = EXISTENCIA_INICIAL;
    }
}

void mostrar_menu(const Producto productos[])
{
    char pesos[LONG_PESOS];
    int i;

    printf("\n===== MAQUINA EXPENDEDORA =====\n");
    for (i = 0; i < NUM_PRODUCTOS; i++) {
        formatear_pesos(productos[i].precio, pesos);
        printf("%2d. %-24s %8s%s\n",
               i + 1,
               productos[i].nombre,
               pesos,
               (productos[i].existencia == 0) ? "  (agotado)" : "");
    }
    printf(" 0. Salir\n");
}

int hay_existencia(const Producto productos[], int indice)
{
    if (indice < 0 || indice >= NUM_PRODUCTOS)
        return 0;
    return (productos[indice].existencia > 0);
}

int descontar_existencia(Producto productos[], int indice)
{
    if (indice < 0 || indice >= NUM_PRODUCTOS)
        return -1;
    if (productos[indice].existencia <= 0)
        return -1;

    productos[indice].existencia--;
    return 0;
}
