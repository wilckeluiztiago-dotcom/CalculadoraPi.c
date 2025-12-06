#ifndef SERIE_CHUDNOVSKY_H
#define SERIE_CHUDNOVSKY_H

#include "tipos_grandes.h"

// Calcula Pi com a precisão especificada (número de dígitos)
// O resultado é retornado em 'res' como um inteiro representando Pi * 10^precisao
void calcular_pi_chudnovsky(size_t digitos, GrandeNumero *res);

#endif // SERIE_CHUDNOVSKY_H
