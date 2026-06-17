/* Grupo 7 - Becerra Octavio, Pereyra Kaluza Nicolás
 *
 * ============================================================================
 * TRABAJO PRACTICO DE MAQUINA 2 - ESTRUCTURA DE DATOS Y ALGORITMOS II
 * ============================================================================
 * Tras analizar los costos de las más de 13.000 operaciones ejecutadas sobre el
 * archivo "padron.dat", se concluye que el diseño de Rebalse Abierto Lineal,
 * aunque simple de implementar, sufre una degradación
 * física al operar con un factor de carga del 65% (rho = 0.65).
 *
 * Los resultados muestran un costo promedio de ~12.5 accesos a disco por
 * operación, producto del "agrupamiento primario" que
 * fusiona múltiples listas de colisiones en bloques densos. El peor escenario
 * registrado (79 baldes leídos y 1232 ranuras consultadas) evidencia la
 * principal debilidad del método: las búsquedas infructuosas. Dado que
 * la búsqueda no puede detenerse en estados LIBRES generados por las bajas,
 * el sistema es forzado a recorrer exhaustivamente largas porciones del archivo
 * hasta encontrar una celda VIRGEN.
 *
 * Se concluye que, para un padrón electoral de 202.000 personas altamente dinámico
 * (con muchas altas y bajas), el Rebalse Abierto Lineal genera un costo
 * excesivo en las operaciones de E/S del disco.
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tipos.h"
#include "RAL.h"
#include "archivo.h"
#include "costos.h"

// Función auxiliar para limpiar el buffer del teclado
void limpiarBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void pausarConsola() {
    printf("\nPresione ENTER para continuar...");
    getchar();
}

void limpiarPantalla() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

int main() {
    int opcion;
    int exito;
    FILE *fp;

    // Intentamos abrir el archivo. Si no existe, lo inicializamos.
    fp = abrirArchivo();
    if (fp == NULL) {
        printf("No se encontro padron.dat. Inicializando estructura nueva...\n");
        inicializarArchivo();
        fp = abrirArchivo();
        if (fp == NULL) {
            printf("No se pudo acceder al archivo.\n");
            return 1;
        }
    }

    do {
        limpiarPantalla();
        printf("\n=========================================\n");
        printf("       PADRON ELECTORAL - SAN LUIS       \n");
        printf("=========================================\n");
        printf("1. Ingreso de nuevo elector (Alta)\n");
        printf("2. Eliminacion de elector (Baja)\n");
        printf("3. Consulta de elector (Evocacion)\n");
        printf("4. Consulta de balde contenedor\n");
        printf("5. Mostrar estructura completa\n");
        printf("6. Analisis de costos (Procesamiento por Lotes)\n");
        printf("0. Salir\n");
        printf("=========================================\n");
        printf("Seleccione una opcion: ");

        if (scanf("%d", &opcion) != 1) {
            limpiarBuffer();
            opcion = -1;
        }

        switch (opcion) {
            case 1: {
                TipoElector e;
                limpiarPantalla();
                printf("\n--- ALTA DE ELECTOR ---\n");
                printf("DNI: "); scanf("%d", &e.dni);
                printf("Circuito: "); scanf("%d", &e.circuito);
                limpiarBuffer();

                printf("Nombre y Apellido: ");
                fgets(e.nombre_apellido, sizeof(e.nombre_apellido), stdin);
                e.nombre_apellido[strcspn(e.nombre_apellido, "\n")] = 0;

                printf("Domicilio: ");
                fgets(e.domicilio, sizeof(e.domicilio), stdin);
                e.domicilio[strcspn(e.domicilio, "\n")] = 0;

                printf("Codigo Postal: "); scanf("%d", &e.cod_postal);
                printf("Mesa: "); scanf("%d", &e.mesa);

                alta(fp, e, &exito);

                if (exito == 1) printf("\n=> Alta exitosa.\n");
                else if (exito == 0) printf("\n=> Error: El elector ya existe.\n");
                else printf("\n=> Error: No hay espacio en la estructura.\n");

                limpiarBuffer();
                pausarConsola();
                break;
            }
            case 2: {
                int dni;
                limpiarPantalla();
                printf("\n--- BAJA DE ELECTOR ---\n");
                printf("Ingrese el DNI a eliminar: ");
                scanf("%d", &dni);

                TipoElector e = evocar(fp, dni, &exito);
                if (exito == 1) {
                    printf("\nElector encontrado:\n");
                    printf("Nombre: %s\nDomicilio: %s\n", e.nombre_apellido, e.domicilio);
                    printf("¿Confirma la eliminacion? (s/n): ");
                    limpiarBuffer();
                    char conf = getchar();
                    if (conf == 's' || conf == 'S') {
                        baja(fp, e, &exito);
                        if (exito == 1) printf("=> Baja exitosa.\n");
                        else printf("=> Error en la baja.\n");
                    } else {
                        printf("=> Baja cancelada por el usuario.\n");
                    }
                } else {
                    printf("=> Elector no encontrado.\n");
                    limpiarBuffer();
                }
                pausarConsola();
                break;
            }
            case 3: {
                int dni;
                limpiarPantalla();
                printf("\n--- CONSULTA DE ELECTOR ---\n");
                printf("Ingrese el DNI: ");
                scanf("%d", &dni);

                TipoElector e = evocar(fp, dni, &exito);
                if (exito == 1) {
                    mostrarElector(&e); // Usamos la funcion modular que definimos en tipos.c
                } else {
                    printf("\n=> Elector no encontrado en el padron.\n");
                }
                limpiarBuffer();
                pausarConsola();
                break;
            }
            case 4: {
                int dni;
                limpiarPantalla();
                printf("\n--- CONSULTA DE BALDE ---\n");
                printf("Ingrese el DNI para ubicar el balde: ");
                scanf("%d", &dni);

                Balde b;
                int nroBalde;
                if (obtener_balde_contenedor(fp, dni, &b, &nroBalde)) {
                    printf("\n--- Balde Contenedor Nro: %d ---\n", nroBalde);
                    for (int j = 0; j < R; j++) {
                        if (b.ranuras[j].elector.dni == VIRGEN) {
                            printf("Ranura %d: VIRGEN\n", j);
                        } else if (b.ranuras[j].elector.dni == LIBRE) {
                            printf("Ranura %d: LIBRE\n", j);
                        } else {
                            printf("Ranura %d: OCUPADA - DNI: %d - Nombre: %s\n", j, b.ranuras[j].elector.dni, b.ranuras[j].elector.nombre_apellido);
                        }
                    }
                } else {
                    printf("\n=> No se encontro un balde contenedor válido.\n");
                }
                limpiarBuffer();
                pausarConsola();
                break;
            }
            case 5: {
                Balde bloque[10];
                int inicio = 0;
                int tam_pagina = 10;
                int leidos;

                limpiarPantalla();
                printf("\n=== ESTRUCTURA DEL PADRON (%d Baldes) ===\n", M);

                while ((leidos = obtener_pagina_estructura(fp, inicio, bloque, tam_pagina)) > 0) {
                    for (int i = 0; i < leidos; i++) {
                        int nroBalde = inicio + i;
                        printf("\nBalde %d:\n", nroBalde);
                        for (int j = 0; j < R; j++) {
                            if (bloque[i].ranuras[j].elector.dni == VIRGEN) {
                                printf("  Ranura [%d] VIRGEN\n", j);
                            } else if (bloque[i].ranuras[j].elector.dni == LIBRE) {
                                printf("  Ranura [%d] LIBRE\n", j);
                            } else {
                                printf("  Ranura [%d] OCUPADA - DNI: %d | %s | %s\n",
                                       j, bloque[i].ranuras[j].elector.dni, bloque[i].ranuras[j].elector.nombre_apellido, bloque[i].ranuras[j].elector.domicilio);
                            }
                        }
                    }

                    inicio += leidos;
                    if (inicio < M) {
                        printf("\n--- Presione ENTER para ver la siguiente pagina de baldes ---\n");
                        limpiarBuffer();
                        getchar();
                    }
                }
                printf("\n=== FIN DE LA ESTRUCTURA ===\n");
                pausarConsola();
                break;
            }
            case 6: {
                limpiarPantalla();
                printf("\n--- ANALISIS DE COSTOS EN LOTE ---\n");
                printf("ADVERTENCIA: Esto borrara todos los datos actuales del padron.\n");
                printf("¿Desea continuar? (s/n): ");
                limpiarBuffer();
                char conf = getchar();
                if (conf != 's' && conf != 'S') {
                    printf("=> Analisis cancelado.\n");
                    pausarConsola();
                    break;
                }

                fclose(fp);
                inicializarArchivo();
                fp = abrirArchivo();
                reiniciarCostos();

                Estadisticas est = {0}; // Inicializamos en cero

                printf("\nEjecutando lote de pruebas en segundo plano...\n");

                procesarLotePruebas(fp, "Electores.txt", &est);

                mostrarCostos(est);

                limpiarBuffer();
                pausarConsola();
                break;
            }
            case 0:
                printf("\nCerrando sistema...\n");
                break;
            default:
                printf("\n=> Opcion invalida. Intente nuevamente.\n");
                limpiarBuffer();
                pausarConsola();
                break;
        }

    } while (opcion != 0);

    if (fp != NULL) {
        fclose(fp);
    }
    return 0;
}
