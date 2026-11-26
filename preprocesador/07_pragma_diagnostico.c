/*
 * 07 - #pragma, #error, #warning y #line
 * ---------------------------------------------------------------------------
 * #pragma son instrucciones específicas del compilador (no del estándar).
 * #error y #warning permiten detener/avisar durante la compilación.
 *
 * Compilar:                 gcc -std=gnu11 -Wall -Wextra 07_pragma.c -o 07
 * Probar #error:            gcc -std=gnu11 -DPROBAR_ERROR 07_pragma.c -o 07
 * Probar #warning:          gcc -std=gnu11 -DPROBAR_AVISO 07_pragma.c -o 07
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

/* --- #pragma message: aviso informativo al compilar ---------------------- */
#pragma message("Compilando el ejemplo 07 (esto lo imprime el compilador)")

/* --- #pragma pack: controlar el relleno (padding) de las estructuras ----- */
#pragma pack(push, 1) /* alineación 1: sin huecos */
typedef struct {
    uint8_t  tipo;
    uint32_t valor;
    uint16_t crc;
} TramaEmpaquetada;
#pragma pack(pop) /* restaurar la alineación anterior */

typedef struct {
    uint8_t  tipo;
    uint32_t valor;
    uint16_t crc;
} TramaNormal;

/* --- _Pragma: la versión "operador" de #pragma, usable en macros --------- */
#define EMPAQUETAR    _Pragma("pack(push, 1)")
#define DESEMPAQUETAR _Pragma("pack(pop)")

EMPAQUETAR
typedef struct {
    uint8_t  a;
    uint32_t b;
} TramaConMacro;
DESEMPAQUETAR

/* --- Silenciar un aviso concreto del compilador -------------------------- */
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-variable"
#endif
static void demo_aviso_silenciado(void)
{
    int variable_sin_usar = 42; /* normalmente daría -Wunused-variable */
    puts("  (variable_sin_usar existe, pero su aviso esta silenciado)");
}
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

/* --- #error / #warning condicionales ------------------------------------- */
#ifdef PROBAR_ERROR
#error "Detenido a proposito: compilaste con -DPROBAR_ERROR"
#endif

#ifdef PROBAR_AVISO
#warning "Aviso a proposito: compilaste con -DPROBAR_AVISO"
#endif

int main(void)
{
    printf("sizeof(TramaEmpaquetada) = %zu\n", sizeof(TramaEmpaquetada));
    printf("sizeof(TramaNormal)      = %zu\n", sizeof(TramaNormal));
    printf("offsetof normal: tipo=%zu valor=%zu crc=%zu\n",
           offsetof(TramaNormal, tipo),
           offsetof(TramaNormal, valor),
           offsetof(TramaNormal, crc));
    printf("sizeof(TramaConMacro)    = %zu\n", sizeof(TramaConMacro));

    demo_aviso_silenciado();

    puts("\n-- #line cambia lo que ven __LINE__ y __FILE__ --");
#line 100 "fichero_virtual.c"
    printf("  ahora __LINE__ = %d y __FILE__ = %s\n", __LINE__, __FILE__);

    /*
     * Advertencias:
     *  - #pragma pack no es portable entre compiladores ni arquitecturas;
     *    para protocolos binarios, serializar campo a campo suele ser mejor.
     *  - Desalinear datos puede provocar accesos lentos o fallos en algunas
     *    arquitecturas (ARM antiguas, por ejemplo).
     */
    return 0;
}
