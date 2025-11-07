#ifndef INVENTARIO_H
#define INVENTARIO_H

#define MAX_PRODUCTOS 10
#define LARGO_NOMBRE 50

// Entrada: lee cantidad, luego nombres y precios (con validación básica)
void ingresarProductos(char nombres[][LARGO_NOMBRE], float precios[], int *cantidad);

// Cálculos
float precioTotal(const float precios[], int cantidad);
float precioPromedio(const float precios[], int cantidad);
int indiceMayor(const float precios[], int cantidad);
int indiceMenor(const float precios[], int cantidad);

// Búsqueda por nombre (insensible a mayúsculas/minúsculas). Devuelve índice o -1.
int buscarPorNombre(const char nombres[][LARGO_NOMBRE], int cantidad, const char consulta[]);

// Utilidades
void quitarNuevaLinea(char s[]);
void aMinusculas(const char s[], char salida[]);

#endif
