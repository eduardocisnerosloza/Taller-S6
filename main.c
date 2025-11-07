#include <stdio.h>
#include <string.h>
#include "inventario.h"

void mostrarMenu() {
    printf("\n--- Menú de Inventario ---\n");
    printf("1) Mostrar precio total\n");
    printf("2) Mostrar precio promedio\n");
    printf("3) Mostrar producto más caro\n");
    printf("4) Mostrar producto más barato\n");
    printf("5) Buscar producto por nombre\n");
    printf("0) Salir\n");
    printf("Elija una opción: ");
}

int main(void) {
    char nombres[MAX_PRODUCTOS][LARGO_NOMBRE];
    float precios[MAX_PRODUCTOS];
    int cantidad = 0;

    printf("=== Gestor de Inventario (Sin estructuras / Sin punteros) ===\n");
    ingresarProductos(nombres, precios, &cantidad);
    if (cantidad == 0) {
        printf("No se cargaron productos. Saliendo...\n");
        return 0;
    }

    int opcion;
    do {
        mostrarMenu();
        if (scanf("%d", &opcion) != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            opcion = -1;
        }
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}

        if (opcion == 1) {
            printf("Precio total: %.2f\n", precioTotal(precios, cantidad));
        } else if (opcion == 2) {
            printf("Precio promedio: %.2f\n", precioPromedio(precios, cantidad));
        } else if (opcion == 3) {
            int idx = indiceMayor(precios, cantidad);
            if (idx >= 0) printf("Más caro: %s (%.2f)\n", nombres[idx], precios[idx]);
        } else if (opcion == 4) {
            int idx = indiceMenor(precios, cantidad);
            if (idx >= 0) printf("Más barato: %s (%.2f)\n", nombres[idx], precios[idx]);
        } else if (opcion == 5) {
            char consulta[LARGO_NOMBRE];
            printf("Ingrese nombre a buscar: ");
            if (fgets(consulta, LARGO_NOMBRE, stdin) == NULL) consulta[0] = '\0';
            if (consulta[0] != '\0') {
                size_t n = strlen(consulta);
                if (n && (consulta[n-1] == '\n' || consulta[n-1] == '\r')) consulta[n-1] = '\0';
            }
            int idx = buscarPorNombre((const char (*)[LARGO_NOMBRE])nombres, cantidad, consulta);
            if (idx >= 0) {
                printf("Encontrado: %s, precio: %.2f\n", nombres[idx], precios[idx]);
            } else {
                printf("Producto '%s' no encontrado.\n", consulta);
            }
        } else if (opcion == 0) {
            printf("¡Hasta luego!\n");
        } else {
            printf("Opción inválida.\n");
        }
    } while (opcion != 0);

    return 0;
}
