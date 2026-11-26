/*
 * 06 - Rotaciones, extracción de bytes y endianness
 * ---------------------------------------------------------------------------
 * Rotar es como desplazar, pero los bits que salen por un lado entran por
 * el otro. También se muestran los idiomas para extraer y componer bytes.
 *
 * Compilar:  gcc -std=gnu11 -Wall -Wextra 06_rotaciones_y_bytes.c -o 06
 */
#include <stdint.h>
#include <stdio.h>

static uint32_t rotar_izquierda(uint32_t x, unsigned n)
{
    n %= 32u;
    if (n == 0)
        return x;
    return (x << n) | (x >> (32u - n));
}

static uint32_t rotar_derecha(uint32_t x, unsigned n)
{
    n %= 32u;
    if (n == 0)
        return x;
    return (x >> n) | (x << (32u - n));
}

static uint8_t byte_n(uint32_t x, unsigned n) /* n = 0 es el menos significativo */
{
    return (uint8_t)((x >> (8u * n)) & 0xFFu);
}

static uint32_t componer(uint8_t b3, uint8_t b2, uint8_t b1, uint8_t b0)
{
    return ((uint32_t)b3 << 24) | ((uint32_t)b2 << 16) |
           ((uint32_t)b1 << 8)  |  (uint32_t)b0;
}

static int es_pequeno_endian(void)
{
    uint16_t v = 0x0102;
    const uint8_t *p = (const uint8_t *)&v;
    return p[0] == 0x02; /* el byte bajo primero -> little endian */
}

static void volcar(const char *titulo, const void *datos, size_t n)
{
    const uint8_t *p = datos;
    printf("%s (%zu bytes)\n  ", titulo, n);
    for (size_t i = 0; i < n; ++i)
        printf("%02X ", p[i]);
    printf("\n  ");
    for (size_t i = 0; i < n; ++i)
        putchar((p[i] >= 0x20 && p[i] < 0x7F) ? (char)p[i] : '.');
    putchar('\n');
}

int main(void)
{
    uint32_t x = 0x80000001u; /* bit 31 y bit 0 */

    puts("-- Rotaciones --");
    printf("x             = 0x%08X\n", x);
    printf("rotar_izq(x,1)= 0x%08X  (el bit 31 pasa al 0)\n", rotar_izquierda(x, 1));
    printf("rotar_der(x,1)= 0x%08X  (el bit 0 pasa al 31)\n", rotar_derecha(x, 1));
    printf("rotar_izq(x,32)=0x%08X  (vuelve al inicio)\n", rotar_izquierda(x, 32));

    puts("\n-- Extraer bytes (independiente de la endianness) --");
    uint32_t color = 0x11223344u;
    printf("color = 0x%08X\n", color);
    printf("byte 3 = 0x%02X, byte 2 = 0x%02X, byte 1 = 0x%02X, byte 0 = 0x%02X\n",
           byte_n(color, 3), byte_n(color, 2), byte_n(color, 1), byte_n(color, 0));

    puts("\n-- Componer un valor a partir de bytes --");
    uint32_t armado = componer(0xAA, 0xBB, 0xCC, 0xDD);
    printf("componer(AA,BB,CC,DD) = 0x%08X\n", armado);

    puts("\n-- Endianness de esta máquina --");
    printf("es little endian? %s\n", es_pequeno_endian() ? "si" : "no");

    puts("\n-- Volcado hexadecimal en memoria --");
    uint32_t numero = 0x01020304u;
    volcar("uint32_t 0x01020304", &numero, sizeof numero);

    const char *texto = "Hola";
    volcar("cadena \"Hola\"", texto, 4);

    /*
     * La extracción con >> y & da SIEMPRE el byte lógico correcto,
     * sea cual sea la endianness. El volcado de memoria, en cambio,
     * cambia según la máquina: no enviar structs crudos por red.
     */
    return 0;
}
