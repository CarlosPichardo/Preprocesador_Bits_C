/*
 * 03_utilidades.h - Cabecera que incluye otra cabecera
 * ---------------------------------------------------------------------------
 * Aquí se ve por qué hacen falta las guardas: este archivo incluye
 * 03_config.h, y el .c también lo incluye directamente.
 *
 * Alternativa no estándar pero muy extendida:  #pragma once
 * (más simple, pero no forma parte del estándar C).
 */
#ifndef UTILIDADES_H
#define UTILIDADES_H

#include "03_config.h"

#define SALUDO "Hola desde utilidades.h"

static inline int doble(int x)
{
    return 2 * x;
}

#endif /* UTILIDADES_H */
