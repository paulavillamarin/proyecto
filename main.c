#include <stdio.h>
#include <stdlib.h>
#include "aire.h" 

int main() {
    Zona zonas[MAX_ZONAS];
    int opcion;

    inicializarZonas(zonas);
    cargarDatos(zonas); 

    do {
        mostrarMenu();
        scanf("%d", &opcion);

        switch(opcion) {
            case 1:
                ingresarDatos(zonas);
                guardarDatos(zonas); 
                break;
            case 2:
                generarReporte(zonas);
                break;
            case 3:
                guardarDatos(zonas);
                printf("Saliendo...\n");
                break;
            default:
                printf("Opcion incorrecta.\n");
        }
    } while(opcion != 3);

    return 0;
}