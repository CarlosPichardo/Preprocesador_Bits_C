/*
 * 02 - Macros con parámetros (macros de función)
 * ---------------------------------------------------------------------------
 * Una macro con parámetros NO es una función:
 *   - Sustituye texto en el lugar de la llamada (no hay llamada real).
 *   - Cada parámetro puede evaluarse MÁS DE UNA VEZ (efectos secundarios).
 *   - No respeta tipos ni ámbitos.
 *
 * Compilar:  gcc -std=gnu11 -Wall -Wextra 02_macros_funcion.c -o 02
 */
#include <stdio.h>

/* --- Paréntesis en cada parámetro y en el resultado ---------------------- */
#define CUADRADO_MAL(x)  x * x
#define CUADRADO_BIEN(x) ((x) * (x))

/* --- Doble evaluación: MAX evalúa dos veces uno de sus argumentos -------- */
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* --- Macro de varias sentencias: envolver en do { } while (0) ------------ */
#define INTERCAMBIAR_MAL(a, b) { int t = (a); (a) = (b); (b) = t; }
#define INTERCAMBIAR(a, b) \
    do {                   \
        int t = (a);       \
        (a) = (b);         \
        (b) = t;           \
    } while (0)

/* La misma idea como función: sin sorpresas, con tipos. */
static inline int cuadrado(int x)
{
    return x * x;
}

int main(void)
{
    puts("-- Sustitución de texto --");
    /* CUADRADO_MAL(2+3) -> 2+3*2+3 -> 11 */
    printf("CUADRADO_MAL(2+3)  = %d\n", CUADRADO_MAL(2 + 3));
    printf("CUADRADO_BIEN(2+3) = %d\n", CUADRADO_BIEN(2 + 3));
    printf("cuadrado(2+3)      = %d\n", cuadrado(2 + 3));

    puts("\n-- Doble evaluación de argumentos --");
    /* Con i = 20 la condición es cierta y la rama elegida vuelve a hacer i++:
     * la macro incrementa i DOS veces. Una función solo lo haría una. */
    int i = 20;
    int m = MAX(i++, 10);
    printf("MAX(i++, 10) = %d, i = %d  (i se incrementó dos veces)\n", m, i);

    i = 3;
    int f = cuadrado(i++); /* la función recibe el valor una sola vez */
    printf("cuadrado(i++) = %d, i = %d\n", f, i);

    puts("\n-- Macro multilínea segura con do { } while (0) --");
    int a = 1, b = 2;
    if (a == 1)
        INTERCAMBIAR(a, b);
    else
        puts("no se ejecuta");
    printf("a = %d, b = %d\n", a, b);

    /*
     * INTERCAMBIAR_MAL(a, b) dentro de un if/else daría un error de
     * compilación ("else without a previous if") porque la macro termina
     * en ';' y deja un bloque suelto. Probarlo cambiando la línea anterior.
     *
     * Regla práctica:
     *   - Expresión  -> ((...)) con paréntesis.
     *   - Sentencias -> do { ... } while (0).
     *   - Si se puede, usar static inline en lugar de macro.
     */
    return 0;
}
