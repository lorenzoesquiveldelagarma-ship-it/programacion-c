//Lorenzo Esquivel de la Garma


#include "locales.h"

// Valida formato aaaa-mm-dd y dias segun mes y bisiesto
int validar_fecha(const char *fecha)
{
    int a, m, d;
    int dias[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    char extra;

    if (strlen(fecha) != 10 || sscanf(fecha, "%d-%d-%d%c", &a, &m, &d, &extra) != 3)
        return 0;

    if (a < 1800 || a > 2100 || m < 1 || m > 12 || d < 1)
        return 0;

    if (m == 2 && ((a % 4 == 0 && a % 100 != 0) || a % 400 == 0))
        return d <= 29;

    return d <= dias[m];
}

// Valida formato horas (00:00 a 23:59)
int validar_hora(const char *hora)
{
    int h, m;
    char extra;

    if (strlen(hora) != 5 || sscanf(hora, "%d:%d%c", &h, &m, &extra) != 2)
        return 0;

    return (h >= 0 && h <= 23 && m >= 0 && m <= 59);
}

// Validar clave IATA
int validar_iata(const char *iata)
{
    int i;

    if (strlen(iata) != 3)
        return 0;

    for (i = 0; i < 3; i++) {
        if ((iata[i] < 'A' || iata[i] > 'Z') && (iata[i] < 'a' || iata[i] > 'z'))
            return 0;
    }

    return 1;
}

// Convierte la clave IATA a mayusculas
void normalizar_iata(char *iata)
{
    int i;
    for (i = 0; iata[i] != '\0'; i++)
        iata[i] = (char)toupper((unsigned char)iata[i]);
}

// Lee una cadena 
int leer_cadena(char *destino, int tam, const char *mensaje)
{
    char buffer[256];

    while (1) {
        printf("%s: ", mensaje);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL)
            return 0;

        buffer[strcspn(buffer, "\r\n")] = '\0';

        if (buffer[0] == '\0') {
            printf("Error: este campo no puede estar vacio.\n");
            continue;
        }
        if (strchr(buffer, '|') != NULL) {
            printf("Error: el caracter '|' no esta permitido.\n");
            continue;
        }

        strncpy(destino, buffer, tam - 1);
        destino[tam - 1] = '\0';
        return 1;
    }
}

// Lee un entero dentro de un rango 
int leer_entero(const char *mensaje, int min, int max)
{
    char buffer[64], *fin;
    long valor;

    while (1) {
        printf("%s (%d a %d): ", mensaje, min, max);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL)
            return min;

        buffer[strcspn(buffer, "\r\n")] = '\0';
        valor = strtol(buffer, &fin, 10);

        if (buffer[0] != '\0' && *fin == '\0' && valor >= min && valor <= max)
            return (int)valor;

        printf("Error: ingrese un valor valido entre %d y %d.\n", min, max);
    }
}
