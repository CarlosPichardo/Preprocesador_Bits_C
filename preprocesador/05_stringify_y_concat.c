/*
 * 05 - Operadores del preprocesador: # (stringify) y ## (concatenación)
 * ---------------------------------------------------------------------------
 *  #x   convierte el argumento en una cadena literal.
 *  a##b pega dos tokens para formar uno nuevo.
 *
 * Compilar:  gcc -std=gnu11 -Wall -Wextra 05_stringify_y_concat.c -o 05
 */
#include <stdio.h>

/* --- # : el argumento se convierte en texto ------------------------------ */
#define TEXTO(x)          #x
/* Doble nivel: expande las macros antes de convertir a texto. */
#define TEXTO_EXPANDIDO(x) TEXTO(x)

/* --- ## : unir tokens ---------------------------------------------------- */
#define CONCAT(a, b) a##b

/* --- Generación de código: un getter por campo --------------------------- */
typedef struct {
    int edad;
    int peso;
} Persona;

#define CREAR_GETTER(nombre, campo)                  \
    static int obtener_##nombre(const Persona *p)    \
    {                                                \
        return p->campo;                             \
    }

CREAR_GETTER(edad, edad)
CREAR_GETTER(peso, peso)

/* --- Macros variádicas: __VA_ARGS__ -------------------------------------- */
/* El "##" delante de __VA_ARGS__ es una extensión de GCC que elimina la
 * coma cuando no hay argumentos variables. En C23 existe __VA_OPT__(,). */
#define LOG(fmt, ...) printf("[LOG] " fmt "\n", ##__VA_ARGS__)
#define IMPRIMIR(...) printf(__VA_ARGS__)

int main(void)
{
    puts("-- Operador # (stringify) --");
    printf("TEXTO(hola)          = %s\n", TEXTO(hola));
    printf("TEXTO(1 + 2)         = %s\n", TEXTO(1 + 2));
    printf("TEXTO(__LINE__)      = %s\n", TEXTO(__LINE__));      /* literal */
    printf("TEXTO_EXPANDIDO(__LINE__) = %s\n", TEXTO_EXPANDIDO(__LINE__));

    puts("\n-- Operador ## (concatenación) --");
    int CONCAT(variable, 1) = 10;
    int CONCAT(variable, 2) = 20;
    printf("variable1 + variable2 = %d\n", variable1 + variable2);

    Persona p = { .edad = 30, .peso = 75 };
    printf("obtener_edad(&p) = %d\n", obtener_edad(&p));
    printf("obtener_peso(&p) = %d\n", obtener_peso(&p));

    puts("\n-- Macros variádicas --");
    LOG("sin argumentos extra");
    LOG("con datos: %d y %s", 42, "texto");
    IMPRIMIR("IMPRIMIR funciona como printf: %d\n", 7);

    /*
     * Aviso: # y ## se aplican ANTES de expandir los argumentos.
     * Para "stringificar" el valor de una macro hacen falta dos niveles
     * (TEXTO_EXPANDIDO). Es el mismo truco que se usa en assert().
     */
    return 0;
}
