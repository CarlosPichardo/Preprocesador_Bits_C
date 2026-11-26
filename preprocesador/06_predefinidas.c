/*
 * 06 - Macros predefinidas por el compilador
 * ---------------------------------------------------------------------------
 * El compilador define macros útiles para depurar y para saber con qué
 * herramientas se está compilando.
 *
 * Compilar:  gcc -std=gnu11 -Wall -Wextra 06_predefinidas.c -o 06
 */
#include <stdio.h>

#define AQUI() printf("  -> %s:%d en %s()\n", __FILE__, __LINE__, __func__)

static void funcion_de_ejemplo(void)
{
    AQUI(); /* imprime el archivo y la línea REAL de la llamada */
}

int main(void)
{
    puts("-- Ubicación --");
    printf("__FILE__ = %s\n", __FILE__);
    printf("__LINE__ = %d\n", __LINE__);
    AQUI();
    funcion_de_ejemplo();

    puts("\n-- Fecha y hora de compilación --");
    printf("__DATE__ = %s\n", __DATE__);
    printf("__TIME__ = %s\n", __TIME__);
    printf("__TIMESTAMP__ = %s\n", __TIMESTAMP__);

    puts("\n-- Estándar y compilador --");
    printf("__STDC__              = %d\n", __STDC__);
#ifdef __STDC_VERSION__
    printf("__STDC_VERSION__      = %ldL\n", __STDC_VERSION__);
#endif
#ifdef __GNUC__
    printf("__GNUC__              = %d.%d.%d\n",
           __GNUC__, __GNUC_MINOR__, __GNUC_PATCHLEVEL__);
#endif
#ifdef _WIN32
    puts("_WIN32 definido (Windows)");
#endif

    puts("\n-- __COUNTER__: entero que crece en cada uso --");
    printf("__COUNTER__ = %d\n", __COUNTER__);
    printf("__COUNTER__ = %d\n", __COUNTER__);
    printf("__COUNTER__ = %d\n", __COUNTER__);

    /*
     * __func__ NO es una macro: es un identificador predefinido (C99),
     * de tipo array de const char, dentro de cada función.
     *
     * __COUNTER__ se usa para generar nombres únicos:
     *   #define UNICO(nombre) CONCAT(nombre, __COUNTER__)
     *
     * __DATE__/__TIME__ cambian en cada compilación: no sirven para
     * versionar un binario de forma reproducible.
     */
    return 0;
}
