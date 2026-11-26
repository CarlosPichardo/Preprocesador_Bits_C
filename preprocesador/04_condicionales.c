/*
 * 04 - Compilación condicional: #if, #ifdef, #ifndef, #elif, #else
 * ---------------------------------------------------------------------------
 * Permite que el mismo código genere binarios distintos según la
 * configuración, la plataforma o la versión.
 *
 * Compilar normal:        gcc -std=gnu11 -Wall -Wextra 04_condicionales.c -o 04
 * Sin depuración:         gcc -std=gnu11 -Wall -Wextra -DNDEBUG 04_condicionales.c -o 04
 */
#include <stdio.h>

/* --- Configuración por defecto (sobrescribible con -D en la línea de
 *     comandos; -D gana porque llega antes que este #define) --------------- */
#ifndef DEPURACION
#define DEPURACION 1
#endif

#define VERSION_MAYOR 2
#define VERSION_MENOR 1
#define _WIN32 1
/* --- Macro que desaparece por completo en modo producción ---------------- */
#if DEPURACION
#define LOG(msg) printf("[DEBUG] %s\n", (msg))
#else
#define LOG(msg) ((void)0) /* no genera código */
#endif

/* --- #ifdef / #ifndef ---------------------------------------------------- */
#ifdef _WIN32
#define PLATAFORMA "Windows"
#elif defined(__linux__)
#define PLATAFORMA "Linux"
#elif defined(__APPLE__)
#define PLATAFORMA "macOS"
#else
#define PLATAFORMA "desconocida"
#endif

/* --- Comparaciones numéricas y operador defined -------------------------- */
#if VERSION_MAYOR > 2 || (VERSION_MAYOR == 2 && VERSION_MENOR >= 1)
#define TIENE_FUNCION_NUEVA 1
#else
#define TIENE_FUNCION_NUEVA 0
#endif

/* --- Bloque desactivado: #if 0 (mejor que comentarios anidados) ---------- */
#if 0
Esta zona no se compila; puede contener código roto o comentarios /* anidados */
#endif

int main(void)
{
    printf("DEPURACION           = %d\n", DEPURACION);
    printf("PLATAFORMA           = %s\n", PLATAFORMA);
    printf("TIENE_FUNCION_NUEVA  = %d\n", TIENE_FUNCION_NUEVA);

    LOG("mensaje de depuracion (desaparece con -DNDEBUG)");

    /*
     * #if solo admite expresiones con constantes enteras y macros ya
     * definidas. NO se pueden usar variables ni sizeof.
     *
     * #ifdef X  equivale a  #if defined(X)
     * #ifndef X equivale a  #if !defined(X)
     */
    return 0;
}
