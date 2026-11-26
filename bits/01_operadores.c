/*
 * 01 - Operadores de bit: & | ^ ~ << >>
 * ---------------------------------------------------------------------------
 * Los enteros se guardan en binario. Estos operadores actúan bit a bit,
 * sin acarreo (a diferencia de + y -).
 *
 * Compilar:  gcc -std=gnu11 -Wall -Wextra 01_operadores.c -o 01
 */
#include <stdint.h>
#include <stdio.h>

static void bin8(uint8_t v)
{
    for (int i = 7; i >= 0; --i)
        putchar(((v >> i) & 1u) ? '1' : '0');
}

int main(void)
{
    uint8_t a = 0xCA; /* 1100 1010 */
    uint8_t b = 0x6E; /* 0110 1110 */

    puts("-- Valores de partida --");
    printf("a = 0x%02X = ", a); bin8(a); putchar('\n');
    printf("b = 0x%02X = ", b); bin8(b); putchar('\n');

    puts("\n-- Operaciones bit a bit --");
    printf("a & b  (AND) = 0x%02X = ", (uint8_t)(a & b));  bin8(a & b);  puts("  -> 1 solo si ambos son 1");
    printf("a | b  (OR)  = 0x%02X = ", (uint8_t)(a | b));  bin8(a | b);  puts("  -> 1 si alguno es 1");
    printf("a ^ b  (XOR) = 0x%02X = ", (uint8_t)(a ^ b));  bin8(a ^ b);  puts("  -> 1 si son distintos");
    printf("~a     (NOT) = 0x%02X = ", (uint8_t)(~a));     bin8((uint8_t)~a); puts("  -> invierte todos");

    puts("\n-- Desplazamientos --");
    printf("a << 1 = 0x%02X = ", (uint8_t)(a << 1)); bin8((uint8_t)(a << 1)); puts("  -> multiplica por 2");
    printf("a >> 2 = 0x%02X = ", (uint8_t)(a >> 2)); bin8((uint8_t)(a >> 2)); puts("  -> divide por 4");

    puts("\n-- Cuidado con la precedencia --");
    /* El aviso -Wparentheses es intencionado: & tiene menos prioridad que == */
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wparentheses"
#endif
    printf("a & 1 == 0   se interpreta como  a & (1 == 0)  = %d\n", a & 1 == 0);
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
    printf("(a & 1) == 0 da                              = %d\n", (a & 1) == 0);

    puts("\n-- Desplazamiento de negativos (implementación definida) --");
    int negativo = -8;
    printf("-8 >> 1 = %d  (en GCC/MSVC suele ser aritmético: -4)\n", negativo >> 1);

    puts("\n-- Desplazamientos no válidos (comportamiento indefinido) --");
    printf("Evitar: x << 32 con un entero de 32 bits, o desplazar negativos.\n");

    /*
     * Reglas de oro:
     *  - Usar tipos SIN signo (uint8_t, uint32_t) para máscaras y registros.
     *  - Sufijo u en las constantes: 1u << 31 (no 1 << 31).
     *  - No desplazar >= ancho del tipo, ni cantidades negativas.
     */
    return 0;
}
