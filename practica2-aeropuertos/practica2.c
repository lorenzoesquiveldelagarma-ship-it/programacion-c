//Lorenzo Esquivel de la Garma


#include "locales.h"

// Muestra el menu principal y lee una opcion valida 
int despliegaMenu(void)
{
    printf("\n=== SISTEMA DE AEROPUERTOS Y VUELOS ===\n");
    printf("1. Agregar un aeropuerto\n");
    printf("2. Agregar un vuelo\n");
    printf("3. Buscar aeropuerto\n");
    printf("4. Borrar aeropuerto\n");
    printf("5. Borrar un vuelo\n");
    printf("6. Buscar un vuelo\n");
    printf("7. Salir\n");
    return leer_entero("Seleccione una opcion", 1, 7);
}

int main(void)
{
    aeropuerto *inicio = NULL;
    int opcion;

    cargarInformacion(&inicio);

    do {
        opcion = despliegaMenu();

        switch (opcion) {
            case 1: {
                datos_aeropuerto a;
                char clave[10];

                do {
                    leer_cadena(clave, sizeof(clave), "Clave IATA (3 letras)");
                    normalizar_iata(clave);
                    if (!validar_iata(clave))
                        printf("Error: la clave IATA debe contener exactamente 3 letras.\n");
                } while (!validar_iata(clave));

                if (buscarAeropuerto(inicio, clave) != NULL) {
                    printf("Error: el aeropuerto con clave %s ya existe.\n", clave);
                    break;
                }

                strcpy(a.iata, clave);
                leer_cadena(a.nombre, sizeof(a.nombre), "Nombre del aeropuerto");
                leer_cadena(a.estado, sizeof(a.estado), "Estado");
                leer_cadena(a.pais, sizeof(a.pais), "Pais");
                a.anio = leer_entero("Anio de inauguracion", 1800, 2026);

                agregarAeropuerto(&inicio, a);
                printf("Aeropuerto %s agregado exitosamente.\n", a.iata);
                break;
            }

            case 2: {
                char clave[10];
                aeropuerto *aero;
                datos_vuelo v;

                leer_cadena(clave, sizeof(clave), "Clave IATA del aeropuerto");
                normalizar_iata(clave);
                aero = buscarAeropuerto(inicio, clave);

                if (aero == NULL) {
                    printf("Aeropuerto %s no encontrado.\n", clave);
                    break;
                }

                leer_cadena(v.vuelo, sizeof(v.vuelo), "Numero de vuelo");
                if (buscarVuelo(aero->vuelos, v.vuelo) != NULL) {
                    printf("Error: el vuelo %s ya existe en este aeropuerto.\n", v.vuelo);
                    break;
                }

                leer_cadena(v.aerolinea, sizeof(v.aerolinea), "Aerolinea");
                leer_cadena(v.origen, sizeof(v.origen), "Origen");
                leer_cadena(v.destino, sizeof(v.destino), "Destino");

                do {
                    leer_cadena(v.fecha_llegada, sizeof(v.fecha_llegada), "Fecha llegada (aaaa-mm-dd)");
                    if (!validar_fecha(v.fecha_llegada))
                        printf("Error: fecha invalida. Use formato aaaa-mm-dd.\n");
                } while (!validar_fecha(v.fecha_llegada));

                do {
                    leer_cadena(v.hora_llegada, sizeof(v.hora_llegada), "Hora llegada (hh:mm)");
                    if (!validar_hora(v.hora_llegada))
                        printf("Error: hora invalida. Use formato hh:mm (00:00 a 23:59).\n");
                } while (!validar_hora(v.hora_llegada));

                agregarVuelo(&aero->vuelos, v);
                printf("Vuelo %s agregado exitosamente al aeropuerto %s.\n", v.vuelo, aero->info.iata);
                break;
            }

            case 3: {
                char clave[10];
                aeropuerto *aero;

                leer_cadena(clave, sizeof(clave), "Clave IATA a buscar");
                normalizar_iata(clave);
                aero = buscarAeropuerto(inicio, clave);

                if (aero == NULL)
                    printf("Aeropuerto %s no encontrado.\n", clave);
                else
                    mostrarAeropuerto(aero);
                break;
            }

            case 4: {
                char clave[10];

                leer_cadena(clave, sizeof(clave), "Clave IATA del aeropuerto a borrar");
                normalizar_iata(clave);
                borrarAeropuerto(&inicio, clave);
                break;
            }

            case 5: {
                char clave[10], num_vuelo[20];
                aeropuerto *aero;

                leer_cadena(clave, sizeof(clave), "Clave IATA del aeropuerto");
                normalizar_iata(clave);
                aero = buscarAeropuerto(inicio, clave);

                if (aero == NULL) {
                    printf("Aeropuerto %s no encontrado.\n", clave);
                    break;
                }

                leer_cadena(num_vuelo, sizeof(num_vuelo), "Numero de vuelo a borrar");
                borrarVuelo(&aero->vuelos, num_vuelo);
                break;
            }

            case 6: {
                char clave[10], num_vuelo[20];

                leer_cadena(clave, sizeof(clave), "Clave IATA del aeropuerto");
                normalizar_iata(clave);
                leer_cadena(num_vuelo, sizeof(num_vuelo), "Numero de vuelo");
                buscarVueloEnAeropuerto(inicio, clave, num_vuelo);
                break;
            }

            case 7: {
                guardarInformacion(inicio);
                liberarEspacio(&inicio);
                printf("Datos guardados y memoria liberada. Hasta luego!\n");
                break;
            }

            default:
                printf("Opcion no valida.\n");
                break;
        }
    } while (opcion != 7);

    return 0;
}
