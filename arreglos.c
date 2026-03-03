#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    int numAlumnos;

    // Mensaje de bienvenida
    printf("====================================================\n");
    printf("       SISTEMA DE CALIFICACIONES - PARCIALES        \n");
    printf("====================================================\n");

    // Solicitar cantidad de alumnos
    printf("Ingrese la cantidad de alumnos: ");
    scanf("%d", &numAlumnos);
    getchar(); // Limpiar buffer

    // ==============================
    // Crear matriz dinámica [3][numAlumnos]
    // ==============================
    int **calificaciones = (int **)malloc(3 * sizeof(int *));
    for (int i = 0; i < 3; i++) {
        calificaciones[i] = (int *)malloc(numAlumnos * sizeof(int));
    }

    // ==============================
    // Arreglos dinámicos para nombres y grupos
    // ==============================
    char **nombres = (char **)malloc(numAlumnos * sizeof(char *));
    char **grupos  = (char **)malloc(numAlumnos * sizeof(char *));

    for (int i = 0; i < numAlumnos; i++) {
        nombres[i] = (char *)malloc(100 * sizeof(char));
        grupos[i]  = (char *)malloc(50 * sizeof(char));
    }

    // ==============================
    // Llenado de datos
    // ==============================
    for (int i = 0; i < numAlumnos; i++) {
        printf("\n--- Alumno %d ---\n", i + 1);

        printf("  Nombre: ");
        fgets(nombres[i], 100, stdin);
        nombres[i][strcspn(nombres[i], "\n")] = '\0';

        printf("  Grupo: ");
        fgets(grupos[i], 50, stdin);
        grupos[i][strcspn(grupos[i], "\n")] = '\0';

        for (int j = 0; j < 3; j++) {
            printf("  Calificacion Parcial %d: ", j + 1);
            scanf("%d", &calificaciones[j][i]);
            getchar();
        }
    }

    // ==============================
    // Calcular promedios
    // ==============================
    float *promedioAlumno = (float *)malloc(numAlumnos * sizeof(float));

    for (int i = 0; i < numAlumnos; i++) {
        int suma = 0;
        for (int j = 0; j < 3; j++) {
            suma += calificaciones[j][i];
        }
        promedioAlumno[i] = suma / 3.0f;
    }

    float promedioParcial[3] = {0};

    for (int j = 0; j < 3; j++) {
        int suma = 0;
        for (int i = 0; i < numAlumnos; i++) {
            suma += calificaciones[j][i];
        }
        promedioParcial[j] = suma / (float)numAlumnos;
    }

    // ==============================
    // Imprimir tabla
    // ==============================
    int colW = 12;
    int totalAncho = 20 + (colW * numAlumnos) + 18;

    printf("\n");

    for (int k = 0; k < totalAncho; k++) printf("-");
    printf("\n");

    printf("%-20s", "");
    for (int i = 0; i < numAlumnos; i++) {
        printf("%-*s", colW, nombres[i]);
    }
    printf("%-18s\n", "Promedio Parcial");

    for (int k = 0; k < totalAncho; k++) printf("-");
    printf("\n");

    const char *parcialNombre[] = {"Parcial 1", "Parcial 2", "Parcial 3"};

    for (int j = 0; j < 3; j++) {
        printf("%-20s", parcialNombre[j]);
        for (int i = 0; i < numAlumnos; i++) {
            printf("%-*d", colW, calificaciones[j][i]);
        }
        printf("%-18.2f\n", promedioParcial[j]);
    }

    for (int k = 0; k < totalAncho; k++) printf("-");
    printf("\n");

    printf("%-20s", "Promedio Alumno");
    for (int i = 0; i < numAlumnos; i++) {
        printf("%-*0.2f", colW, promedioAlumno[i]);
    }
    printf("\n");

    for (int k = 0; k < totalAncho; k++) printf("-");
    printf("\n");

    // ==============================
    // Liberar memoria
    // ==============================
    for (int i = 0; i < 3; i++) {
        free(calificaciones[i]);
    }
    free(calificaciones);

    for (int i = 0; i < numAlumnos; i++) {
        free(nombres[i]);
        free(grupos[i]);
    }

    free(nombres);
    free(grupos);
    free(promedioAlumno);

    return 0;
}