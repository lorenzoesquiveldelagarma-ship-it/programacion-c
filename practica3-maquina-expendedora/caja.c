#include <stdio.h>
#include <string.h>
#include "local.h"
#include "caja.h"

long calcular_cambio(long monto, long precio)
{
    return monto - precio;
}

int hay_cambio(long caja, long cambio)
{
    return (cambio <= caja);
}

int actualizar_caja(long *caja, long monto, long cambio)
{
    *caja = *caja + monto - cambio;
    return 0;
}

void formatear_pesos(long centavos, char *destino)
{
    long valor = centavos;
    long pesos;
    int cent;
    char temp[32];
    int i = 0, j = 0;

    if (valor < 0) {
        destino[j++] = '-';
        valor = -valor;
    }
    destino[j++] = '$';

    pesos = valor / 100;
    cent = (int)(valor % 100);

    if (pesos == 0) {
        temp[i++] = '0';
    } else {
        while (pesos > 0) {
            temp[i++] = (char)('0' + (pesos % 10));
            pesos /= 10;
        }
    }

    while (i > 0) {
        destino[j++] = temp[--i];
    }

    destino[j++] = '.';
    destino[j++] = (char)('0' + (cent / 10));
    destino[j++] = (char)('0' + (cent % 10));
    destino[j] = '\0';
}

int texto_a_centavos(const char *texto, long *centavos)
{
    long pesos = 0, cent = 0;
    char *punto;

    if (!texto || !centavos || strchr(texto, '-'))
        return -1;

    punto = strchr(texto, '.');
    if (punto == NULL) {
        if (sscanf(texto, "%ld", &pesos) == 1 && pesos >= 0) {
            *centavos = pesos * 100;
            return 0;
        }
    } else {
        if (strlen(punto + 1) > 2)
            return -1;
        if (sscanf(texto, "%ld.%ld", &pesos, &cent) == 2) {
            if (pesos >= 0 && cent >= 0) {
                if (strlen(punto + 1) == 1)
                    cent *= 10;
                *centavos = pesos * 100 + cent;
                return 0;
            }
        } else if (sscanf(texto, "%ld.", &pesos) == 1 && pesos >= 0) {
            *centavos = pesos * 100;
            return 0;
        }
    }
    return -1;
}
