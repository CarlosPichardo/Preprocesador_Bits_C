/*
 * 01 - #define de objetos: constantes simbólicas
 * ---------------------------------------------------------------------------
 * El preprocesador trabaja ANTES del compilador: sustituye texto, no conoce
 * tipos, ni ámbitos, ni precedencia. Por eso hay que poner paréntesis.
 *
 * Compilar:  gcc -std=gnu11 -Wall -Wextra 01_define_objeto.c -o 01
 */
#include <stdio.h>

/* --- Sustitución literal de texto ---------------------------------------- */
#define TAMANO_BUFFER 16
#define NOMBRE_APP    "ejemplosC"
#define PI            3.14159265358979323846

/* --- El error clásico: falta de paréntesis ------------------------------- */
#define SUMA_MAL   1 + 2
#define SUMA_BIEN (1 + 2)

/* --- Alternativas con tipo y ámbito -------------------------------------- */
enum { TAMANO_MAX = 32 };              /* constante entera, visible al depurador */
static const double pi_const = 3.14159265358979323846; /* tiene dirección */

int main(void)
{
    printf("TAMANO_BUFFER = %d\n", TAMANO_BUFFER);
    printf("NOMBRE_APP    = %s\n", NOMBRE_APP);
    printf("PI            = %.15f\n", PI);
    printf("pi_const      = %.15f\n", pi_const);
    printf("TAMANO_MAX    = %d\n", TAMANO_MAX);

    puts("\n-- Precedencia: el preprocesador solo pega texto --");
    /* SUMA_MAL * 3  se convierte en  1 + 2 * 3  = 7  (¡no 9!) */
    printf("SUMA_MAL  * 3 = %d   (1 + 2*3)\n", SUMA_MAL * 3);
    printf("SUMA_BIEN * 3 = %d   ((1+2)*3)\n", SUMA_BIEN * 3);

    puts("\n-- #undef: se puede redefinir una macro --");
#undef TAMANO_BUFFER
#define TAMANO_BUFFER 64
    printf("TAMANO_BUFFER tras #undef = %d\n", TAMANO_BUFFER);

    /*
     * Resumen:
     *  - #define no reserva memoria: no existe &PI.
     *  - const y enum sí tienen tipo y ámbito (mejor para depurar).
     *  - En macros con expresiones: paréntesis SIEMPRE.
     */
    return 0;
}
