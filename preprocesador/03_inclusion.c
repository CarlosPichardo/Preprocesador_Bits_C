/*
 * 03 - #include y guardas de inclusión
 * ---------------------------------------------------------------------------
 * #include "archivo.h"  -> primero busca en el directorio del archivo actual.
 * #include <archivo.h>  -> busca en los directorios del sistema (-I y rutas).
 *
 * Se incluye 03_config.h DOS veces a propósito (directa y a través de
 * 03_utilidades.h). La guarda #ifndef CONFIG_H evita la doble definición.
 *
 * Compilar:  gcc -std=gnu11 -Wall -Wextra 03_inclusion.c -o 03
 */
#include <stdio.h>

#include "03_config.h"     /* primera inclusión */
#include "03_utilidades.h" /* incluye 03_config.h otra vez */

int config_leer(const char *clave)
{
    /* Simulación de lectura de configuración */
    if (clave == NULL)
        return -1;
    return MAX_CONEXIONES;
}

int main(void)
{
    printf("VERSION_APP    = %s\n", VERSION_APP);
    printf("MAX_CONEXIONES = %d\n", MAX_CONEXIONES);
    printf("SALUDO         = %s\n", SALUDO);
    printf("doble(21)      = %d\n", doble(21));
    printf("config_leer()  = %d\n", config_leer("max_conexiones"));

    /*
     * Buenas prácticas:
     *  - Cada cabecera con guarda (#ifndef NOMBRE_H ...) o #pragma once.
     *  - La cabecera declara, el .c define.
     *  - No definir variables en cabeceras: usar extern y definir en un .c.
     *  - Incluir solo lo necesario.
     */
    return 0;
}
