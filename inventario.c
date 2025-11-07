#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "inventario.h"

void quitarNuevaLinea(char s[]) {
    size_t n = strlen(s);
    if (n && (s[n-1] == '\n' || s[n-1] == '\r')) s[n-1] = '\0';
}

void aMinusculas(const char s[], char salida[]) {
    size_t n = strlen(s);
    for (size_t i = 0; i < n; ++i) salida[i] = (char)tolower((unsigned char)s[i]);
    salida[n] = '\0';
}

static int compararInsensible(const char a[], const char b[]) {
    // compara dos cadenas sin distinguir mayúsculas/minúsculas
    char al[LARGO_NOMBRE], bl[LARGO_NOMBRE];
    aMinusculas(a, al);
    aMinusculas(b, bl);
    return strcmp(al, bl);
}

void ingresarProductos(char nombres[][LARGO_NOMBRE], float precios[], int *cantidad) {
    int n;
    printf("¿Cuántos productos desea ingresar? (1-%d): ", MAX_PRODUCTOS);
    if (scanf("%d", &n) != 1) {
        printf("Entrada inválida. Se registrará 0.\n");
        *cantidad = 0;
        return;
    }
    if (n < 1) n = 0;
    if (n > MAX_PRODUCTOS) n = MAX_PRODUCTOS;
    *cantidad = n;

    // consumir el salto de línea sobrante
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}

    for (int i = 0; i < n; ++i) {
        printf("Nombre del producto %d: ", i+1);
        if (fgets(nombres[i], LARGO_NOMBRE, stdin) == NULL) {
            nombres[i][0] = '\0';
        }
        quitarNuevaLinea(nombres[i]);
        // nombre vacío -> asignar por defecto
        if (nombres[i][0] == '\0') {
            snprintf(nombres[i], LARGO_NOMBRE, "Producto_%d", i+1);
        }

        float precio;
        printf("Precio para '%s': ", nombres[i]);
        while (scanf("%f", &precio) != 1 || precio < 0.0f) {
            printf("Precio inválido. Ingrese un número no negativo: ");
            clearerr(stdin);
            while ((c = getchar()) != '\n' && c != EOF) {}
        }
        precios[i] = precio;

        while ((c = getchar()) != '\n' && c != EOF) {}
    }
}

float precioTotal(const float precios[], int cantidad) {
    float suma = 0.0f;
    for (int i = 0; i < cantidad; ++i) suma += precios[i];
    return suma;
}

float precioPromedio(const float precios[], int cantidad) {
    if (cantidad <= 0) return 0.0f;
    return precioTotal(precios, cantidad) / (float)cantidad;
}

int indiceMayor(const float precios[], int cantidad) {
    if (cantidad <= 0) return -1;
    int idx = 0;
    for (int i = 1; i < cantidad; ++i) if (precios[i] > precios[idx]) idx = i;
    return idx;
}

int indiceMenor(const float precios[], int cantidad) {
    if (cantidad <= 0) return -1;
    int idx = 0;
    for (int i = 1; i < cantidad; ++i) if (precios[i] < precios[idx]) idx = i;
    return idx;
}

int buscarPorNombre(const char nombres[][LARGO_NOMBRE], int cantidad, const char consulta[]) {
    for (int i = 0; i < cantidad; ++i) {
        if (compararInsensible(nombres[i], consulta) == 0) return i;
    }
    return -1;
}
