#include <stdio.h>
#include "costos.h"

static Costos costos;

void reiniciarCostos() {
    costos.accesosBalde = 0;
    costos.ranurasConsultadas = 0;
}

void sumarAccesoBalde() {
    costos.accesosBalde++;
}

void sumarRanura() {
    costos.ranurasConsultadas++;
}

Costos obtenerCostos() {
    return costos;
}

void mostrarCostos(Estadisticas est) {
    printf("\n========================================================================\n");
    printf("                       Analisis de Costos                         \n");
    printf("========================================================================\n");
    printf("| OPERACION   | CANTIDAD | ACC. BALDES | RANURAS CONS. | MAX B. | MAX R. |\n");
    printf("|-------------|----------|-------------|---------------|--------|--------|\n");
    printf("| Altas       | %8ld | %11ld | %13ld | %6ld | %6ld |\n",
           est.altas, est.accesosAltas, est.ranurasAltas, est.maxAccesosAlta, est.maxRanurasAlta);
    printf("| Bajas       | %8ld | %11ld | %13ld | %6ld | %6ld |\n",
           est.bajas, est.accesosBajas, est.ranurasBajas, est.maxAccesosBaja, est.maxRanurasBaja);
    printf("| Evocaciones | %8ld | %11ld | %13ld | %6ld | %6ld |\n",
           est.evocaciones, est.accesosEvocaciones, est.ranurasEvocaciones, est.maxAccesosEvocacion, est.maxRanurasEvocacion);
    printf("========================================================================\n");
}
