#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "aire.h" 

void calcularPrediccion(Zona *z) {
    float p1 = 0.5, p2 = 0.3, p3 = 0.2; // Pesos
    
    // Si hay datos históricos, calculamos el promedio ponderado para TODOS los contaminantes
    if(z->dias_registrados > 0) {
        // PM2.5 y CO2
        z->prediccion.pm25 = z->historial[0].pm25 * p1;
        z->prediccion.co2  = z->historial[0].co2 * p1;
        // SO2 y NO2 (NUEVO)
        z->prediccion.so2  = z->historial[0].so2 * p1;
        z->prediccion.no2  = z->historial[0].no2 * p1;
        
        // Sumar dias anteriores si existen
        if(z->dias_registrados >= 2) {
             z->prediccion.pm25 += z->historial[1].pm25 * p2;
             z->prediccion.co2  += z->historial[1].co2 * p2;
             z->prediccion.so2  += z->historial[1].so2 * p2;
             z->prediccion.no2  += z->historial[1].no2 * p2;
        } else {
             // Relleno simple
             z->prediccion.pm25 += z->historial[0].pm25 * p2;
             z->prediccion.co2  += z->historial[0].co2 * p2;
             z->prediccion.so2  += z->historial[0].so2 * p2;
             z->prediccion.no2  += z->historial[0].no2 * p2;
        }
        
        if(z->dias_registrados >= 3) {
             z->prediccion.pm25 += z->historial[2].pm25 * p3;
             z->prediccion.co2  += z->historial[2].co2 * p3;
             z->prediccion.so2  += z->historial[2].so2 * p3;
             z->prediccion.no2  += z->historial[2].no2 * p3;
        } else {
             z->prediccion.pm25 += z->historial[0].pm25 * p3;
             z->prediccion.co2  += z->historial[0].co2 * p3;
             z->prediccion.so2  += z->historial[0].so2 * p3;
             z->prediccion.no2  += z->historial[0].no2 * p3;
        }
    } else {
        // Si es el primer día, la predicción es igual al actual
        z->prediccion = z->actual;
    }

    // Ajuste por Clima 
    if (z->clima_actual.velocidad_viento < 5.0) {
        z->prediccion.pm25 *= 1.15;
        z->prediccion.co2  *= 1.15;
        z->prediccion.so2  *= 1.15;
        z->prediccion.no2  *= 1.15;
    }
    if (z->clima_actual.humedad > 80.0) {
        z->prediccion.pm25 *= 0.90; // La lluvia baja las partículas
    }
}

void inicializarZonas(Zona *zonas) {
    char *nombres[MAX_ZONAS] = {"Centro", "Norte", "Sur", "Este", "Oeste"};
    for(int i = 0; i < MAX_ZONAS; i++) {
        zonas[i].id = i + 1;
        strcpy(zonas[i].nombre, nombres[i]);
        zonas[i].dias_registrados = 0;
        memset(zonas[i].historial, 0, sizeof(zonas[i].historial));
    }
}

void cargarDatos(Zona *zonas) {
    FILE *f = fopen(ARCHIVO_BD, "rb");
    if(f) {
        fread(zonas, sizeof(Zona), MAX_ZONAS, f);
        fclose(f);
        printf("Datos cargados.\n");
    }
}

void guardarDatos(Zona *zonas) {
    FILE *f = fopen(ARCHIVO_BD, "wb");
    if(f) {
        fwrite(zonas, sizeof(Zona), MAX_ZONAS, f);
        fclose(f);
        printf("Datos guardados.\n");
    } else {
        printf("Error al guardar en disco.\n");
    }
}

void ingresarDatos(Zona *zonas) {
    for(int i = 0; i < MAX_ZONAS; i++) {
        printf("\n[%s] Ingrese Temp(C), Viento(km/h), Humedad(%%): ", zonas[i].nombre);
        scanf("%f %f %f", &zonas[i].clima_actual.temperatura, 
                          &zonas[i].clima_actual.velocidad_viento, 
                          &zonas[i].clima_actual.humedad);

        // ESTA ES LA PARTE NUEVA QUE PIDE LOS 4 DATOS
        printf("[%s] Ingrese Contaminacion (CO2 PM2.5 NO2 SO2): ", zonas[i].nombre);
        scanf("%f %f %f %f", &zonas[i].actual.co2, 
                             &zonas[i].actual.pm25, 
                             &zonas[i].actual.no2, 
                             &zonas[i].actual.so2);
        
        // Mover historial (Shift)
        for(int k = DIAS_HISTORICO - 1; k > 0; k--) {
            zonas[i].historial[k] = zonas[i].historial[k-1];
        }
        zonas[i].historial[0] = zonas[i].actual;
        
        if(zonas[i].dias_registrados < DIAS_HISTORICO) zonas[i].dias_registrados++;

        calcularPrediccion(&zonas[i]);
    }
    printf("Datos procesados correctamente.\n");
}

void generarReporte(Zona *zonas) {
    FILE *f = fopen(ARCHIVO_REPORTE, "w");
    if(!f) {
        printf("Error al crear reporte.\n");
        return;
    }

    fprintf(f, "REPORTE DETALLADO DE CALIDAD DEL AIRE (Estandar AQI)\n");

    for(int i = 0; i < MAX_ZONAS; i++) {
        fprintf(f, "ZONA: %s (ID: %d)\n", zonas[i].nombre, zonas[i].id);
        fprintf(f, "   Clima: Viento %.1f km/h, Humedad %.1f%%\n", 
                zonas[i].clima_actual.velocidad_viento, zonas[i].clima_actual.humedad);
        
        // DATOS ACTUALES
        fprintf(f, "   [MONITOREO ACTUAL]\n");
        fprintf(f, "    - PM2.5: %.2f\n", zonas[i].actual.pm25);
        fprintf(f, "    - SO2:   %.2f\n", zonas[i].actual.so2);
        fprintf(f, "    - NO2:   %.2f\n", zonas[i].actual.no2);
        fprintf(f, "    - CO2:   %.2f\n", zonas[i].actual.co2);

        // PREDICCIONES
        fprintf(f, "   [PREDICCION 24 HORAS]\n");
        fprintf(f, "    - PM2.5: %.2f\n", zonas[i].prediccion.pm25);
        fprintf(f, "    - SO2:   %.2f\n", zonas[i].prediccion.so2);
        fprintf(f, "    - NO2:   %.2f\n", zonas[i].prediccion.no2);

        // Tomamos el valor mas alto entre el actual y la prediccion para seguridad
        float pm25_evaluar = zonas[i].actual.pm25;
        if (zonas[i].prediccion.pm25 > pm25_evaluar) {
            pm25_evaluar = zonas[i].prediccion.pm25;
        }

        
        if (pm25_evaluar <= 50.0) {
            fprintf(f, "   ESTADO: BUENO (Good - Verde)\n");
            fprintf(f, "   RIESGO: Ninguno. La calidad del aire es satisfactoria.\n");
        } 
        else if (pm25_evaluar <= 100.0) {
            fprintf(f, "   ESTADO: MODERADO (Moderate - Amarillo)\n");
            fprintf(f, "   RIESGO: Aceptable. Personas muy sensibles deben cuidarse.\n");
        }
        else if (pm25_evaluar <= 150.0) {
            fprintf(f, "   ESTADO: DANINO PARA GRUPOS SENSIBLES (Naranja)\n");
            fprintf(f, "   RIESGO: Ninos y asmaticos deben reducir esfuerzos al aire libre.\n");
        }
        else if (pm25_evaluar <= 200.0) {
            fprintf(f, "   ESTADO: DANINO (Unhealthy - Rojo)\n");
            fprintf(f, "   ACCION: ALERTA. Todos deben reducir actividades fisicas.\n");
        }
        else if (pm25_evaluar <= 300.0) {
            fprintf(f, "   ESTADO: MUY DANINO (Very Unhealthy - Morado)\n");
            fprintf(f, "   ACCION: ALERTA DE SALUD. Evitar salir.\n");
        }
        else {
            fprintf(f, "   ESTADO: PELIGROSO (Hazardous - Marron)\n");
            fprintf(f, "   ACCION: EMERGENCIA SANITARIA. Nadie debe salir.\n");
        }

    }

    fclose(f);
    printf("Reporte generado exitosamente en '%s' usando la tabla AQI.\n", ARCHIVO_REPORTE);
}

void mostrarMenu() {
    printf("\n SISTEMA DE GESTION AMBIENTAL \n");
    printf("1. Ingresar Datos y Calcular Predicciones\n");
    printf("2. Generar Reporte Completo (Alertas y Recomendaciones)\n");
    printf("3. Guardar y Salir\n");
    printf("Seleccione opcion: ");
}