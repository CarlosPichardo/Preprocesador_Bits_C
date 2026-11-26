# Ejemplos de C: preprocesador y operaciones de bit

Colección de ejemplos independientes, comentados en español, para explicar en
clase o en un laboratorio:

1. **`preprocesador/`** — qué hace el preprocesador y cómo usarlo sin dispararte
   en el pie.
2. **`bits/`** — operadores de bit, máscaras, banderas, campos de bits y trucos
   clásicos (incluido un registro de hardware simulado).

Cada archivo se compila y se ejecuta por separado; imprime por pantalla lo que
quiere demostrar.

---

## Requisitos

- `gcc` (probado con GCC 16.1 de MSYS2/ucrt64) o `clang`.
- PowerShell 5.1 o superior para el script de compilación.

## Cómo compilar y ejecutar todo

```powershell
.\build.ps1
```

El script compila cada `.c` con `-std=gnu11 -Wall -Wextra -O2`, ejecuta el
binario y guarda la salida en `salida/`. Los ejecutables quedan en `build/`.

Opciones:

```powershell
.\build.ps1 -SoloCompilar              # compilar sin ejecutar
.\build.ps1 -CC clang                  # usar otro compilador
.\build.ps1 -Estandar c11              # otro estándar (ver nota abajo)
```

> `gnu11` es el valor por defecto porque el ejemplo 05 del preprocesador usa
> `, ##__VA_ARGS__`, una extensión de GCC. En C23 se sustituye por `__VA_OPT__`.

## Compilar un solo ejemplo a mano

```powershell
gcc -std=gnu11 -Wall -Wextra preprocesador\01_define_objeto.c -o 01.exe
.\01.exe
```

Para ver **lo que hace realmente el preprocesador** antes de compilar:

```powershell
gcc -E -P preprocesador\01_define_objeto.c
```

Para probar los avisos y errores intencionados del ejemplo 07:

```powershell
gcc -std=gnu11 -DPROBAR_ERROR preprocesador\07_pragma_diagnostico.c -o 07
gcc -std=gnu11 -DPROBAR_AVISO preprocesador\07_pragma_diagnostico.c -o 07
```

---

## Índice de ejemplos

### Preprocesador

| Archivo | Qué explica |
|---|---|
| `01_define_objeto.c` | `#define` de constantes, precedencia, `#undef`, `const`/`enum` como alternativas. |
| `02_macros_funcion.c` | Macros con parámetros, doble evaluación, `do { } while (0)`, `static inline`. |
| `03_inclusion.c` + `03_config.h` + `03_utilidades.h` | `#include`, guardas `#ifndef`, doble inclusión, `#pragma once`. |
| `04_condicionales.c` | `#if`, `#ifdef`, `#ifndef`, `#elif`, `#else`, `defined()`, `#if 0`. |
| `05_stringify_y_concat.c` | `#` (stringify), `##` (concatenación), generación de código, `__VA_ARGS__`. |
| `06_predefinidas.c` | `__FILE__`, `__LINE__`, `__func__`, `__DATE__`, `__COUNTER__`, versión del estándar. |
| `07_pragma_diagnostico.c` | `#pragma pack`, `#pragma message`, `_Pragma`, silenciar avisos, `#error`, `#warning`, `#line`. |

### Bits

| Archivo | Qué explica |
|---|---|
| `01_operadores.c` | `&`, `\|`, `^`, `~`, `<<`, `>>`, tablas de verdad, precedencia, desplazamiento de negativos. |
| `02_mascaras.c` | Crear máscaras (`BIT`, `MASCARA`) y los cuatro idiomas: poner, borrar, alternar, consultar. |
| `03_flags_permisos.c` | Banderas de permisos en un entero, combinar con `\|`, comprobar con `&`, revocar con `&= ~`. |
| `04_campos_de_bits.c` | Bit-fields de C frente a máscaras manuales; `sizeof`, relleno, truncamiento. |
| `05_registro_embedded.c` | Registros `volatile` estilo GPIO, `BSRR` atómico, leer-modificar-escribir. |
| `06_rotaciones_y_bytes.c` | Rotaciones, extracción/composición de bytes, endianness, volcado hexadecimal. |
| `07_popcount_paridad.c` | Contar bits, paridad, potencias de dos, `x & -x`, invertir bits, builtins de GCC. |

---

## Chuleta: directivas del preprocesador

| Directiva | Para qué sirve |
|---|---|
| `#define NOMBRE valor` | Sustituir texto por un valor. |
| `#define MACRO(a, b) ...` | Macro con parámetros (sustitución de texto). |
| `#undef NOMBRE` | Eliminar una macro. |
| `#include "x.h"` / `<x.h>` | Insertar el contenido de otro archivo. |
| `#if expr` / `#elif` / `#else` / `#endif` | Compilación condicional con expresiones constantes. |
| `#ifdef` / `#ifndef` | Compilar solo si la macro está / no está definida. |
| `defined(X)` | Operador usable dentro de `#if`. |
| `#error "msg"` | Detener la compilación con un mensaje. |
| `#warning "msg"` | Avisar sin detener (extensión común). |
| `#pragma ...` | Instrucciones específicas del compilador. |
| `#line n "f"` | Cambiar lo que ven `__LINE__` y `__FILE__`. |
| `#` (dentro de macro) | Convertir el argumento en cadena. |
| `##` (dentro de macro) | Pegar dos tokens. |

Reglas de oro:

- El preprocesador **no conoce tipos**: solo pega texto.
- Paréntesis en cada parámetro y en el resultado de una macro.
- Preferir `const`, `enum` y `static inline` cuando sea posible.
- Las guardas de inclusión evitan redefiniciones.
- `#if 0 ... #endif` para desactivar bloques (mejor que comentarios anidados).

## Chuleta: operadores de bit

| Operador | Nombre | Ejemplo | Resultado |
|---|---|---|---|
| `a & b` | AND | `0xCA & 0x6E` | `0x4A` — 1 solo si ambos son 1 |
| `a \| b` | OR | `0xCA \| 0x6E` | `0xEE` — 1 si alguno es 1 |
| `a ^ b` | XOR | `0xCA ^ 0x6E` | `0xA4` — 1 si son distintos |
| `~a` | NOT | `~0xCA` (8 bits) | `0x35` — invierte todos |
| `a << n` | Desplazar izq. | `0xCA << 1` | `0x94` — multiplica por 2 |
| `a >> n` | Desplazar der. | `0xCA >> 2` | `0x32` — divide por 4 |

Idiomas imprescindibles:

```c
x |=  (1u << n);        /* poner el bit n a 1        */
x &= ~(1u << n);        /* poner el bit n a 0        */
x ^=  (1u << n);        /* alternar el bit n         */
if (x & (1u << n)) { }  /* consultar el bit n        */
```

## Errores comunes que ilustran los ejemplos

- `#define CUADRADO(x) x*x` → `CUADRADO(2+3)` da 11, no 25.
- `MAX(i++, 10)` puede incrementar `i` dos veces.
- `if (x) MACRO_MULTILINEA(); else ...` se rompe sin `do { } while (0)`.
- `a & 1 == 0` se interpreta como `a & (1 == 0)`.
- `1 << 31` desborda un `int` con signo: usar `1u << 31`.
- Desplazar por un valor `>=` al ancho del tipo es comportamiento indefinido.
- Un `struct` empaquetado con `#pragma pack` no es portable entre plataformas.
- Leer-modificar-escribir un registro (`ODR |= ...`) no es atómico.

## Ejercicios propuestos

1. Añade a `02_macros_funcion.c` una macro `MIN3(a, b, c)` segura y compárala
   con una función `static inline`.
2. Cambia `04_condicionales.c` para que `LOG` también imprima `__LINE__`.
3. Escribe una macro `CAMPO(valor, ancho, desplazamiento)` que extraiga un campo
   y úsala en `02_mascaras.c`.
4. Implementa `popcount` con la técnica de tablas de 8 bits y compárala con las
   otras dos versiones de `07_popcount_paridad.c`.
5. Añade a `05_registro_embedded.c` una función `gpio_alternar()` que use
   `BSRR` en lugar de leer-modificar-escribir.
6. Genera el preprocesado de `05_stringify_y_concat.c` con `gcc -E -P` y localiza
   las expansiones de `CONCAT` y `LOG`.
