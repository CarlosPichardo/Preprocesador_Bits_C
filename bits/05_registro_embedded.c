/*
 * 05 - Registros de hardware simulados (estilo microcontrolador)
 * ---------------------------------------------------------------------------
 * En firmware, los periféricos se controlan escribiendo bits en registros
 * mapeados en memoria. Aquí se simulan con variables para poder ejecutar
 * el ejemplo en el PC.
 *
 * Compilar:  gcc -std=gnu11 -Wall -Wextra 05_registro_embedded.c -o 05
 */
#include <stdint.h>
#include <stdio.h>

/* --- "Registro" de un GPIO ficticio -------------------------------------- */
typedef struct {
    volatile uint32_t MODER; /* modo de cada pin (2 bits por pin) */
    volatile uint32_t ODR;   /* nivel de salida                  */
    volatile uint32_t BSRR;  /* set/reset atómico                */
} GPIO_TypeDef;

static GPIO_TypeDef gpio_simulado;

#define GPIOA (&gpio_simulado)
#define PIN(n) (1u << (n))

/* BSRR: bits 0-15 ponen a 1; bits 16-31 ponen a 0 (write-1-to-set/clear) */
static inline void gpio_set(GPIO_TypeDef *g, uint32_t pines)
{
    g->BSRR = pines;    /* en hardware, esto ya cambia el pin */
    g->ODR |= pines;    /* simulación: reflejamos el efecto en ODR */
}

static inline void gpio_reset(GPIO_TypeDef *g, uint32_t pines)
{
    g->BSRR = pines << 16;
    g->ODR &= ~pines;   /* simulación */
}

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
    puts("-- Estado inicial --");
    printf("ODR = 0x%08X = ", GPIOA->ODR); bin32(GPIOA->ODR); putchar('\n');

    puts("\n-- Encender pines 0, 2 y 5 con BSRR (atómico) --");
    gpio_set(GPIOA, PIN(0) | PIN(2) | PIN(5));
    printf("ODR = 0x%08X = ", GPIOA->ODR); bin32(GPIOA->ODR); putchar('\n');

    puts("\n-- Apagar el pin 2 con BSRR --");
    gpio_reset(GPIOA, PIN(2));
    printf("ODR = 0x%08X = ", GPIOA->ODR); bin32(GPIOA->ODR); putchar('\n');

    puts("\n-- Alternar el pin 5: lectura + XOR + escritura --");
    GPIOA->ODR ^= PIN(5);
    printf("ODR = 0x%08X = ", GPIOA->ODR); bin32(GPIOA->ODR); putchar('\n');

    puts("\n-- Configurar el modo del pin 3 (2 bits por pin) --");
    /* MODER: pin 3 ocupa los bits 6-7; 01 = salida */
    GPIOA->MODER &= ~(0x3u << (3 * 2)); /* limpiar primero */
    GPIOA->MODER |=  (0x1u << (3 * 2)); /* luego escribir  */
    printf("MODER = 0x%08X (pin 3 = %u)\n",
           GPIOA->MODER, (GPIOA->MODER >> (3 * 2)) & 0x3u);

    /*
     * Por qué volatile: el compilador no puede cachear el registro ni
     * eliminar escrituras "que nadie lee"; el hardware sí las observa.
     *
     * Por qué BSRR: ODR ^= PIN(5) es leer-modificar-escribir. Si llega una
     * interrupción entre la lectura y la escritura y cambia otro pin, ese
     * cambio se pierde. BSRR hace la operación en un solo acceso.
     *
     * En código real, además, el compilador puede reordenar accesos:
     * se usan barreras (__DSB(), atomic_thread_fence) cuando importa el orden.
     */
    return 0;
}
