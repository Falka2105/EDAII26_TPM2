#ifndef RAL_H_INCLUDED
#define RAL_H_INCLUDED

#include <stdio.h>
#include "tipos.h"
#include "costos.h"

int hashing(int dni, int M_tabla);

// Localizar
void localizar(FILE *fp, int dni_buscado, TipoElector *e_encontrado, int *nroBalde, int *nroRanura, int *exito);

// Operaciones ABM (Alta, Baja, Modificación/Evocación)
int alta(FILE *fp, TipoElector a, int *exito);
void baja(FILE *fp, TipoElector e_baja, int *exito);
TipoElector evocar(FILE *fp, int dni, int *exito);

// Operaciones de Recorrido y Extracción de datos
int obtener_balde_contenedor(FILE *fp, int dni_buscado, Balde *b, int *nroBalde);
int obtener_pagina_estructura(FILE *fp, int inicio, Balde *bloque, int cantidad);

#endif // RAL_H_INCLUDED
