#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "RAL.h"
#include "archivo.h"
#include "costos.h"
#include "tipos.h"

/* Función de Hashing */
int hashing(int dni, int M_tabla) {
    char x[8];
    int longitud, i;
    int contador = 0;
    sprintf(x, "%d", dni);
    longitud = strlen(x);
    for (i = 0; i < longitud; i++) {
        contador += ((int)x[i]) * (i + 1);
    }
    return (contador % M_tabla);
}

void localizar(FILE *fp, int dni_buscado, TipoElector *e_encontrado, int *nroBalde, int *nroRanura, int *resultado) {
    int i = hashing(dni_buscado, M);
    int pasos = 0;

    int primerLibreBalde = -1;
    int primerLibreRanura = -1;

    *nroBalde = -1;
    *nroRanura = -1;
    *resultado = 0; // 0 = no encontrado (o insertar), 1 = encontrado, -1 = lleno

    Balde b;

    while (pasos < M) {
        leerBalde(fp, i, &b);

        for (int j = 0; j < R; j++) {
            sumarRanura();

            int dni_actual = b.ranuras[j].elector.dni;

            /* 1. Ranura OCUPADA con el DNI buscado */
            if (dni_actual == dni_buscado) {
                if (e_encontrado != NULL) *e_encontrado = b.ranuras[j].elector;
                *nroBalde = i;
                *nroRanura = j;
                *resultado = 1;
                return;
            }

            /* 2. Ranura LIBRE: guardar para inserción */
            if (dni_actual == LIBRE && primerLibreBalde == -1) {
                primerLibreBalde = i;
                primerLibreRanura = j;
            }

            /* 3. Ranura VIRGEN: el elemento no existe */
            if (dni_actual == VIRGEN) {
                if (primerLibreBalde != -1) {
                    *nroBalde = primerLibreBalde;
                    *nroRanura = primerLibreRanura;
                } else {
                    *nroBalde = i;
                    *nroRanura = j;
                }
                *resultado = 0;
                return;
            }
        }
        i = (i + 1) % M;
        pasos++;
    }

    /* Estructura llena */
    if (primerLibreBalde != -1) {
        *nroBalde = primerLibreBalde;
        *nroRanura = primerLibreRanura;
        *resultado = 0;
    } else {
        *resultado = -1;
    }
}

/* Alta */
int alta(FILE *fp, TipoElector a, int *exito) {
    int nroBalde, nroRanura, res;
    localizar(fp, a.dni, NULL, &nroBalde, &nroRanura, &res);

    if (res == 1) { *exito = 0; return 0; } // Ya existe

    if (nroBalde != -1) {
        Balde b;
        leerBalde(fp, nroBalde, &b);
        b.ranuras[nroRanura].elector = a;
        escribirBalde(fp, nroBalde, &b);
        *exito = 1;
        return 1;
    }
    *exito = -1; // Tabla llena
    return 0;
}

/* Baja */
void baja(FILE *fp, TipoElector e_baja, int *exito) {
    int nroBalde, nroRanura, res;
    TipoElector encontrado;

    localizar(fp, e_baja.dni, &encontrado, &nroBalde, &nroRanura, &res);

    if (res == 1) {
        // Verificar que los datos coincidan
        if (encontrado.dni == e_baja.dni) {
            Balde b;
            leerBalde(fp, nroBalde, &b);
            b.ranuras[nroRanura].elector.dni = LIBRE;
            escribirBalde(fp, nroBalde, &b);
            *exito = 1;
        } else {
            *exito = -1;
        }
    } else {
        *exito = -1;
    }
}

/* Evocar */
TipoElector evocar(FILE *fp, int dni, int *exito) {
    int nroBalde, nroRanura;
    TipoElector aux = {0};

    localizar(fp, dni, &aux, &nroBalde, &nroRanura, exito);

    return aux;
}

/* Funciones de Extracción */
int obtener_balde_contenedor(FILE *fp, int dni_buscado, Balde *b, int *nroBalde) {
    int nroRanura, exito;
    localizar(fp, dni_buscado, NULL, nroBalde, &nroRanura, &exito);
    if (exito == 1) {
        leerBalde(fp, *nroBalde, b);
        return 1;
    }
    return 0;
}

int obtener_pagina_estructura(FILE *fp, int inicio, Balde *bloque, int cantidad) {
    int leidos = 0;
    for (int i = 0; i < cantidad && (inicio + i) < M; i++) {
        leerBalde(fp, inicio + i, &bloque[i]);
        leidos++;
    }
    return leidos;
}
