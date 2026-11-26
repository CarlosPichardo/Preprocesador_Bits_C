/*
 * 03_config.h - Guarda de inclusión clásica (#ifndef / #define / #endif)
 * ---------------------------------------------------------------------------
 * Sin la guarda, incluir este archivo dos veces provocaría errores de
 * redefinición. La guarda garantiza que el contenido se procese UNA vez.
 */
#ifndef CONFIG_H
#define CONFIG_H

#define VERSION_APP   "1.0.0"
#define MAX_CONEXIONES 8

/* Prototipo: la definición está en 03_inclusion.c */
int config_leer(const char *clave);

#endif /* CONFIG_H */
