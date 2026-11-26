/*
 * 07 - Trucos clásicos con bits: popcount, paridad, potencias de 2
 * ---------------------------------------------------------------------------
 * Algoritmos que aparecen en checksums, allocadores, hashing y drivers.
 *
 * Compilar:  gcc -std=gnu11 -Wall -Wextra 07_popcount_paridad.c -o 07
 */
#include <stdint.h>
#include <stdio.h>

/* Contar bits a 1 recorriendo todos los bits: O(ancho) */
static unsigned popcount_ingenuo(uint32_t x)
{
    unsigned n = 0;
    while (x) {
        n += x & 1u;
        x >>= 1;
    }
    return n;
}

/* Brian Kernighan: cada iteración borra el bit a 1 más bajo -> O(nº de 1s) */
static unsigned popcount_kernighan(uint32_t x)
{
    unsigned n = 0;
    while (x) {
        x &= x - 1u;
        ++n;
    }
    return n;
}

/* Paridad: 1 si hay un número impar de bits a 1 (XOR de todos los bits) */
static unsigned paridad(uint32_t x)
{
    x ^= x >> 16;
    x ^= x >> 8;
    x ^= x >> 4;
    x &= 0xFu;
    return (0x6996u >> x) & 1u; /* tabla de 16 paridades empaquetada */
}

static int es_potencia_de_dos(uint32_t x)
{
    return x != 0 && (x & (x - 1u)) == 0;
}

static uint32_t siguiente_potencia_de_dos(uint32_t x)
{
    if (x <= 1u)
        return 1u;
    --x;
    x |= x >> 1;
    x |= x >> 2;
    x |= x >> 4;
    x |= x >> 8;
    x |= x >> 16;
    return x + 1u;
}

static uint32_t bit_mas_bajo(uint32_t x)
{
    return x & (~x + 1u); /* x & -x, en aritmética sin signo */
}

static uint32_t invertir_bits(uint32_t x)
{
    uint32_t r = 0;
    for (int i = 0; i < 32; ++i) {
        r = (r << 1) | (x & 1u);
        x >>= 1;
    }
    return r;
}

int main(void)
{
    uint32_t valores[] = { 0u, 1u, 7u, 0x80000000u, 0xF0F0F0F0u, 0xFFFFFFFFu };

    puts("valor        popcount  kernighan  paridad  potencia2  bit_bajo");
    for (size_t i = 0; i < sizeof valores / sizeof valores[0]; ++i) {
        uint32_t v = valores[i];
        printf("0x%08X   %8u  %9u  %7u  %9s  0x%08X\n",
               v, popcount_ingenuo(v), popcount_kernighan(v), paridad(v),
               es_potencia_de_dos(v) ? "si" : "no", bit_mas_bajo(v));
    }

    puts("\n-- Siguiente potencia de dos --");
    for (uint32_t v = 1; v <= 1000; v *= 3)
        printf("siguiente_potencia_de_dos(%4u) = %u\n",
               v, siguiente_potencia_de_dos(v));

    puts("\n-- Invertir bits --");
    printf("invertir_bits(0x00000001) = 0x%08X\n", invertir_bits(0x00000001u));
    printf("invertir_bits(0xF0F0F0F0) = 0x%08X\n", invertir_bits(0xF0F0F0F0u));

#ifdef __GNUC__
    puts("\n-- Comparación con los builtins de GCC --");
    uint32_t v = 0xF0F0F0F0u;
    printf("__builtin_popcount(0x%08X) = %d\n", v, __builtin_popcount(v));
    printf("__builtin_parity(0x%08X)   = %d\n", v, __builtin_parity(v));
    printf("__builtin_clz(1)           = %d\n", __builtin_clz(1u));
    printf("__builtin_ctz(8)           = %d\n", __builtin_ctz(8u));
#endif

    /*
     * Notas:
     *  - x & (x-1) borra el bit a 1 más bajo: base de Kernighan y de la
     *    comprobación de potencia de dos.
     *  - siguiente_potencia_de_dos se desborda si x > 2^31.
     *  - Los builtins de GCC suelen compilarse a una sola instrucción
     *    (POPCNT, CLZ, CTZ) y son mucho más rápidos.
     */
    return 0;
}
