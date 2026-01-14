#ifndef AIRE_H
#define AIRE_H

#include <stdio.h> 
// constantes
#define MAX_ZONAS 5
#define DIAS_HISTORICO 30
#define ARCHIVO_BD "datos_aire.dat"
#define ARCHIVO_REPORTE "reporte_final.txt"

// Limites oms
#define LIMITE_CO2 1000.0
#define LIMITE_PM25 25.0

typedef struct {
    float co2;
    float so2;
    float no2;
    float pm25;
} Contaminantes;

typedef struct {
    float temperatura;
    float velocidad_viento;
    float humedad;
} Clima;

typedef struct {
    int id;
    char nombre[50];
    Contaminantes historial[DIAS_HISTORICO];
    int dias_registrados;
    Contaminantes actual;
    Clima clima_actual;
    Contaminantes prediccion;
} Zona;

void inicializarZonas(Zona *zonas);
void cargarDatos(Zona *zonas);
void guardarDatos(Zona *zonas);
void ingresarDatos(Zona *zonas);
void generarReporte(Zona *zonas);
void mostrarMenu();

#endif