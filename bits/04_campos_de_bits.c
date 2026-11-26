/*
 * 04 - Campos de bits (bit-fields) frente a máscaras manuales
 * ---------------------------------------------------------------------------
 * C permite declarar structs donde cada miembro ocupa un número exacto de
 * bits. Es cómodo, pero el reparto concreto depende del compilador y de la
 * arquitectura: no sirve para protocolos binarios entre plataformas.
 *
 * Compilar:  gcc -std=gnu11 -Wall -Wextra 04_campos_de_bits.c -o 04
 */
#include <stdint.h>
#include <stdio.h>

/* --- Versión con campos de bits ------------------------------------------ */
typedef struct {
    unsigned int encendido : 1; /* 1 bit  */
    unsigned int modo      : 2; /* 2 bits: 0..3 */
    unsigned int velocidad : 3; /* 3 bits: 0..7 */
    unsigned int           : 2; /* relleno anónimo */
    unsigned int nivel     : 8; /* 8 bits: 0..255 */
} EstadoCampos;

/* --- La misma información con máscaras manuales -------------------------- */
typedef uint16_t EstadoManual;

#define BIT_ENCENDIDO  (1u << 0)
#define MODO_DESPLAZA  1u
#define MODO_MASCARA   (0x3u << MODO_DESPLAZA)
#define VEL_DESPLAZA   3u
#define VEL_MASCARA    (0x7u << VEL_DESPLAZA)
#define NIVEL_DESPLAZA 8u
#define NIVEL_MASCARA  (0xFFu << NIVEL_DESPLAZA)

/* --- Union para ver el valor crudo --------------------------------------- */
typedef union {
    EstadoCampos campos;
    uint32_t crudo;
} Vista;

int main(void)
{
    printf("sizeof(EstadoCampos) = %zu bytes\n", sizeof(EstadoCampos));

    EstadoCampos e = { 0 };
    e.encendido = 1;
    e.modo      = 3;
    e.velocidad = 5;
    e.nivel     = 200;

    printf("encendido=%u modo=%u velocidad=%u nivel=%u\n",
           e.encendido, e.modo, e.velocidad, e.nivel);

    puts("\n-- Asignar fuera de rango: se recorta al ancho del campo --");
    /* Con una constante, gcc avisa con -Woverflow; con una variable no puede
     * saberlo en tiempo de compilación, así que usamos volatile. */
    volatile unsigned int siete = 7;
    e.modo = siete; /* solo caben 2 bits: 7 & 0x3 = 3 */
    printf("e.modo = 7  ->  queda %u\n", (unsigned)e.modo);

    Vista v;
    v.campos = e;
    printf("bits crudos = 0x%08X\n", v.crudo);

    puts("\n-- Equivalente con máscaras manuales (portable) --");
    EstadoManual m = 0;
    m |= BIT_ENCENDIDO;
    m |= (EstadoManual)(3u << MODO_DESPLAZA);
    m |= (EstadoManual)(5u << VEL_DESPLAZA);
    m |= (EstadoManual)(200u << NIVEL_DESPLAZA);

    printf("crudo = 0x%04X\n", m);
    printf("encendido=%u modo=%u velocidad=%u nivel=%u\n",
           (m & BIT_ENCENDIDO) ? 1u : 0u,
           (unsigned)((m & MODO_MASCARA) >> MODO_DESPLAZA),
           (unsigned)((m & VEL_MASCARA) >> VEL_DESPLAZA),
           (unsigned)((m & NIVEL_MASCARA) >> NIVEL_DESPLAZA));

    /*
     * Cuándo usar cada uno:
     *  - Campos de bits: ahorrar memoria en RAM interna, código claro,
     *    siempre que el compilador sea el mismo en todo el proyecto.
     *  - Máscaras: protocolos, ficheros, registros de hardware y cualquier
     *    dato que deba tener un formato binario EXACTO.
     */
    return 0;
}
