/*
 * 02 - Máscaras y los cuatro idiomas básicos con bits
 * ---------------------------------------------------------------------------
 *   poner a 1   :  x |=  (1u << n)
 *   poner a 0   :  x &= ~(1u << n)
 *   alternar    :  x ^=  (1u << n)
 *   consultar   :  (x >> n) & 1u     o    (x & (1u << n)) != 0
 *
 * Compilar:  gcc -std=gnu11 -Wall -Wextra 02_mascaras.c -o 02
 */
#include <stdint.h>
#include <stdio.h>

#define BIT(n)                (1u << (n))
#define MASCARA(ancho, despl) (((1u << (ancho)) - 1u) << (despl))

static void bin32(uint32_t v)
{
    for (int i = 31; i >= 0; --i) {
        putchar(((v >> i) & 1u) ? '1' : '0');
        if (i % 8 == 0 && i != 0)
            putchar(' ');
    }
}

int main(void)
{
    uint32_t registro = 0;

    puts("-- Crear máscaras --");
    printf("BIT(3)                  = 0x%08X\n", BIT(3));
    printf("MASCARA(4, 8)           = 0x%08X  (4 bits a partir del 8)\n", MASCARA(4, 8));

    puts("\n-- Poner bits a 1 con |= --");
    registro |= BIT(0);
    registro |= BIT(3);
    registro |= MASCARA(3, 12); /* tres bits: 12, 13 y 14 */
    printf("registro = 0x%08X = ", registro); bin32(registro); putchar('\n');

    puts("\n-- Consultar con & --");
    printf("bit 3 activo?  %s\n", (registro & BIT(3)) ? "si" : "no");
    printf("bit 4 activo?  %s\n", (registro & BIT(4)) ? "si" : "no");
    printf("bits 12-14 = %u\n", (registro & MASCARA(3, 12)) >> 12);

    puts("\n-- Poner a 0 con &= ~ --");
    registro &= ~BIT(3);
    printf("tras borrar bit 3: 0x%08X = ", registro); bin32(registro); putchar('\n');

    puts("\n-- Alternar con ^= --");
    registro ^= BIT(0);
    registro ^= BIT(1);
    printf("tras alternar 0 y 1: 0x%08X = ", registro); bin32(registro); putchar('\n');

    puts("\n-- Escribir un campo completo --");
    uint32_t valor = 5;
    registro = (registro & ~MASCARA(3, 12)) | ((valor & 0x7u) << 12);
    printf("campo 12-14 = %u, registro = 0x%08X\n",
           (registro & MASCARA(3, 12)) >> 12, registro);

    /*
     * MASCARA(ancho, despl) falla si ancho == 32 (1u << 32 es UB).
     * Para 32 bits usar 0xFFFFFFFFu directamente.
     */
    return 0;
}
