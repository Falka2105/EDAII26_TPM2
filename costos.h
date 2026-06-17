#ifndef COSTOS_H_INCLUDED
#define COSTOS_H_INCLUDED

// Costo de la operación actual
typedef struct {
    long accesosBalde;
    long ranurasConsultadas;
} Costos;


typedef struct {
    long altas;
    long bajas;
    long evocaciones;

    long accesosAltas;
    long accesosBajas;
    long accesosEvocaciones;

    long ranurasAltas;
    long ranurasBajas;
    long ranurasEvocaciones;

    long maxAccesosAlta;
    long maxAccesosBaja;
    long maxAccesosEvocacion;

    long maxRanurasAlta;
    long maxRanurasBaja;
    long maxRanurasEvocacion;
} Estadisticas;

// Prototipos de funciones
void reiniciarCostos();
void sumarAccesoBalde();
void sumarRanura();
Costos obtenerCostos();
void mostrarCostos(Estadisticas est);

#endif // COSTOS_H_INCLUDED
