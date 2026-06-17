#ifndef TIPOS_H_INCLUDED
#define TIPOS_H_INCLUDED

// Constantes de tamaño calculadas
#define M 19427
#define R 16

// Constantes para el campo DNI
#define VIRGEN -1
#define LIBRE 0

typedef struct {
    int dni;
    int circuito;
    char nombre_apellido[81];
    char domicilio[151];
    int cod_postal;
    int mesa;
} TipoElector;

// Definición de la Ranura
typedef struct {
    TipoElector elector;
} Ranura;

// Definición del Balde
typedef struct {
    Ranura ranuras[R];
} Balde;

// Prototipos de utilidades
void mostrarElector(const TipoElector *e);
int sonDiferentes(TipoElector e1, TipoElector e2);
void normalizarCadena(char *s);

#endif // TIPOS_H_INCLUDED
