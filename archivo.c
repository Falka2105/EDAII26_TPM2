#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "archivo.h"
#include "costos.h"

#define NOMBRE_ARCHIVO "padron.dat"

/* Calcula el offset (desplazamiento) en bytes del balde nroBalde dentro del archivo.*/
static long offsetBalde(int nroBalde) {
    return (long)nroBalde * sizeof(Balde);
}

FILE* abrirArchivo() {
    FILE *fp = fopen(NOMBRE_ARCHIVO, "r+b");
    if (fp == NULL) {
        fprintf(stderr, "Error: no se pudo abrir '%s'.\n""Ejecute primero inicializarArchivo().\n",NOMBRE_ARCHIVO);
    }
    return fp;
}

void leerBalde(FILE *fp, int nroBalde, Balde *b) {
    fseek(fp, offsetBalde(nroBalde), SEEK_SET);
    fread(b, sizeof(Balde), 1, fp);
    sumarAccesoBalde();   /* costo: 1 acceso a disco por balde leido */
}

void escribirBalde(FILE *fp, int nroBalde, Balde *b) {
    fseek(fp, offsetBalde(nroBalde), SEEK_SET);
    fwrite(b, sizeof(Balde), 1, fp);
    sumarAccesoBalde();   /* costo: 1 acceso a disco por balde escrito */
}

void inicializarArchivo() {
    int i, j;
    Balde b;
    FILE *fp;

    /* Dejar el DNI de todas las ranuras del balde en -1 (VIRGEN) */
    for (j = 0; j < R; j++) {
        b.ranuras[j].elector.dni = VIRGEN;
    }

    fp = fopen(NOMBRE_ARCHIVO, "wb");
    if (fp == NULL) {
        fprintf(stderr, "Error: no se pudo crear '%s'.\n", NOMBRE_ARCHIVO);
        exit(EXIT_FAILURE);
    }

    for (i = 0; i < M; i++) {
        fwrite(&b, sizeof(Balde), 1, fp);
    }

    fclose(fp);
    printf("Archivo '%s' inicializado: %d baldes x %d ranuras.\n",NOMBRE_ARCHIVO, M, R);
    printf("Tamanio total: %.2f MB\n",(double)M * sizeof(Balde) / (1024.0 * 1024.0));
}

int leerRegistroTexto(FILE *fp, TipoElector *e) {
    if (fscanf(fp, "%d", &e->dni) != 1) return 0;

    fscanf(fp, "%d", &e->circuito);
    fgetc(fp);

    fgets(e->nombre_apellido, sizeof(e->nombre_apellido), fp);
    e->nombre_apellido[strcspn(e->nombre_apellido, "\n")] = '\0';

    fgets(e->domicilio, sizeof(e->domicilio), fp);
    e->domicilio[strcspn(e->domicilio, "\n")] = '\0';

    fscanf(fp, "%d", &e->cod_postal);
    fscanf(fp, "%d", &e->mesa);

    return 1;
}

void procesarLotePruebas(FILE *fpDatos, const char *nombreArchivoTxt, Estadisticas *est) {
    FILE *fpTxt = fopen(nombreArchivoTxt, "r");
    if (fpTxt == NULL) {
        printf("Error: No se pudo abrir el lote de pruebas '%s'\n", nombreArchivoTxt);
        return;
    }

    TipoElector e;
    int operacion, res;

    while (fscanf(fpTxt, "%d", &operacion) == 1) {
        reiniciarCostos();

        switch (operacion) {
            case 1: // ALTA
                if (!leerRegistroTexto(fpTxt, &e)) break;
                alta(fpDatos, e, &res);

                Costos c1 = obtenerCostos();
                est->altas++;
                est->accesosAltas += c1.accesosBalde;
                est->ranurasAltas += c1.ranurasConsultadas;
                if (c1.accesosBalde > est->maxAccesosAlta) est->maxAccesosAlta = c1.accesosBalde;
                if (c1.ranurasConsultadas > est->maxRanurasAlta) est->maxRanurasAlta = c1.ranurasConsultadas;
                break;

            case 2: // BAJA
                if (!leerRegistroTexto(fpTxt, &e)) break;
                baja(fpDatos, e, &res);

                Costos c2 = obtenerCostos();
                est->bajas++;
                est->accesosBajas += c2.accesosBalde;
                est->ranurasBajas += c2.ranurasConsultadas;
                if (c2.accesosBalde > est->maxAccesosBaja) est->maxAccesosBaja = c2.accesosBalde;
                if (c2.ranurasConsultadas > est->maxRanurasBaja) est->maxRanurasBaja = c2.ranurasConsultadas;
                break;

            case 3: // EVOCACION
                int dni;
                fscanf(fpTxt, "%d", &dni);
                evocar(fpDatos, dni, &res);

                Costos c3 = obtenerCostos();
                est->evocaciones++;
                est->accesosEvocaciones += c3.accesosBalde;
                est->ranurasEvocaciones += c3.ranurasConsultadas;
                if (c3.accesosBalde > est->maxAccesosEvocacion) est->maxAccesosEvocacion = c3.accesosBalde;
                if (c3.ranurasConsultadas > est->maxRanurasEvocacion) est->maxRanurasEvocacion = c3.ranurasConsultadas;
                break;
        }
    }
    fclose(fpTxt);
}
