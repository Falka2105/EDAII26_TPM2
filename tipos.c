#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "tipos.h"

void mostrarElector(const TipoElector *e) {
    printf("\n========================================\n");
    printf("DNI       : %d\n", e->dni);
    printf("Circuito  : %d\n", e->circuito);
    printf("Nombre    : %s\n", e->nombre_apellido);
    printf("Domicilio : %s\n", e->domicilio);
    printf("CP        : %d\n", e->cod_postal);
    printf("Mesa      : %d\n", e->mesa);
    printf("========================================\n");
}

void normalizarCadena(char *s) {
    int i;
    for (i = 0; s[i]; i++) {
        s[i] = (char)tolower((unsigned char)s[i]);
    }
}

int sonDiferentes(TipoElector e1, TipoElector e2) {
    char n1[81], n2[81], d1[151], d2[151];

    if (e1.dni != e2.dni)           return 1;
    if (e1.circuito != e2.circuito) return 1;
    if (e1.cod_postal != e2.cod_postal) return 1;
    if (e1.mesa != e2.mesa)         return 1;

    strncpy(n1, e1.nombre_apellido, sizeof(n1));
    strncpy(n2, e2.nombre_apellido, sizeof(n2));
    strncpy(d1, e1.domicilio, sizeof(d1));
    strncpy(d2, e2.domicilio, sizeof(d2));

    normalizarCadena(n1);
    normalizarCadena(n2);
    normalizarCadena(d1);
    normalizarCadena(d2);

    if (strcmp(n1, n2) != 0) return 1;
    if (strcmp(d1, d2) != 0) return 1;

    return 0; // Son exactamente iguales
}
