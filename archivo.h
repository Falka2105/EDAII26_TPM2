#ifndef ARCHIVO_H_INCLUDED
#define ARCHIVO_H_INCLUDED

#include <stdio.h>
#include "tipos.h"
#include "costos.h"
#include "RAL.h"

FILE* abrirArchivo();
void leerBalde(FILE *fp, int nroBalde, Balde *b);
void escribirBalde(FILE *fp, int nroBalde, Balde *b);
void inicializarArchivo();

int leerRegistroTexto(FILE *fp, TipoElector *e);
void procesarLotePruebas(FILE *fpDatos, const char *nombreArchivoTxt, Estadisticas *est);

#endif // ARCHIVO_H_INCLUDED
