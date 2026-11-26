/*
 * 03 - Banderas (flags) de permisos con bits
 * ---------------------------------------------------------------------------
 * Un solo entero puede almacenar muchas opciones booleanas: cada bit es
 * una bandera independiente. Es el patrón de open(), de los registros de
 * configuración y de las máquinas de estados.
 *
 * Compilar:  gcc -std=gnu11 -Wall -Wextra 03_flags_permisos.c -o 03
 */
#include <stdint.h>
#include <stdio.h>

typedef uint32_t Permisos;

enum {
    PERM_LECTURA   = 1u << 0, /* 0x01 */
    PERM_ESCRITURA = 1u << 1, /* 0x02 */
    PERM_EJECUCION = 1u << 2, /* 0x04 */
    PERM_BORRADO   = 1u << 3, /* 0x08 */
    PERM_ADMIN     = 1u << 4  /* 0x10 */
};

static const struct {
    Permisos bit;
    const char *nombre;
} TABLA[] = {
    { PERM_LECTURA,   "lectura"   },
    { PERM_ESCRITURA, "escritura" },
    { PERM_EJECUCION, "ejecucion" },
    { PERM_BORRADO,   "borrado"   },
    { PERM_ADMIN,     "admin"     },
};

static int tiene(Permisos p, Permisos bandera)
{
    return (p & bandera) != 0;
}

static void mostrar(const char *etiqueta, Permisos p)
{
    printf("%-22s 0x%02X [", etiqueta, p);
    int primero = 1;
    for (size_t i = 0; i < sizeof TABLA / sizeof TABLA[0]; ++i) {
        if (tiene(p, TABLA[i].bit)) {
            printf("%s%s", primero ? "" : "|", TABLA[i].nombre);
            primero = 0;
        }
    }
    puts("]");
}

int main(void)
{
    Permisos usuario = PERM_LECTURA | PERM_ESCRITURA;
    mostrar("inicial", usuario);

    /* Otorgar: OR */
    usuario |= PERM_EJECUCION;
    mostrar("tras otorgar ejecucion", usuario);

    /* Revocar: AND con el complemento */
    usuario &= ~PERM_ESCRITURA;
    mostrar("tras revocar escritura", usuario);

    /* Alternar: XOR */
    usuario ^= PERM_ADMIN;
    mostrar("tras alternar admin", usuario);
    usuario ^= PERM_ADMIN;
    mostrar("tras alternar admin otra vez", usuario);

    /* Comprobar varias a la vez */
    puts("");
    printf("tiene lectura y ejecucion? %s\n",
           tiene(usuario, PERM_LECTURA | PERM_EJECUCION) ? "si" : "no");
    printf("tiene lectura o admin?     %s\n",
           tiene(usuario, PERM_LECTURA | PERM_ADMIN) ? "si" : "no");

    /*
     * Ojo con la diferencia:
     *   (p & (A|B)) != 0   -> tiene ALGUNA de las dos
     *   (p & (A|B)) == (A|B) -> tiene TODAS
     *
     * Usar siempre constantes con sufijo u: 1u << 31 evita el desbordamiento
     * de un int con signo.
     */
    return 0;
}
