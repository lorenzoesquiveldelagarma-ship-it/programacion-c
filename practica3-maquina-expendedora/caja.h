#ifndef CAJA_H
#define CAJA_H

#include "local.h"

long calcular_cambio(long monto, long precio);
int hay_cambio(long caja, long cambio);
int actualizar_caja(long *caja, long monto, long cambio);
void formatear_pesos(long centavos, char *destino);
int texto_a_centavos(const char *texto, long *centavos);

#endif /* CAJA_H */
