#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "calculo_vivienda.h"
#include "knn.h"

int main(){
    char vacio;
    int j = 0;
    int k;
    ListaViviendas edificio = crear_lista();
    vivienda vivienda;
    FILE *dataset = fopen("Casas_barcelona.csv", "r");

    if(dataset == NULL){
        printf("error al abrir el dataset");
        exit(1);
    }
    while(fscanf(dataset, "%c", &vacio) == 1){
        if(vacio == '\n'){
            break;
        }
    }

    while(fscanf(dataset, "%d", &vivienda.air_conditioner) == 1){
        fscanf(dataset, "%c", &vacio);
        fscanf(dataset, "%d", &vivienda.balcony);
        fscanf(dataset, "%c", &vacio);
        fscanf(dataset, "%f", &vivienda.bath_num);
        fscanf(dataset, "%c", &vacio);
        fscanf(dataset, "%d", &vivienda.built_in_wardrobe);
        fscanf(dataset, "%c", &vacio);
        fscanf(dataset, "%d", &vivienda.chimney);
        fscanf(dataset, "%c", &vacio);
        fscanf(dataset, "%d", &vivienda.garden);
        fscanf(dataset, "%c", &vacio);
        while((fscanf(dataset, "%c", &vacio) == 1) && (vacio != ';') && j < 99){
            vivienda.loc_city[j] = vacio;
            j++;
        }
        vivienda.loc_city[j] = '\0';
        fscanf(dataset, "%f", &vivienda.m2_real);
        fscanf(dataset, "%c", &vacio);
        fscanf(dataset, "%f", &vivienda.room_num);
        fscanf(dataset, "%c", &vacio);
        fscanf(dataset, "%d", &vivienda.storage_room);
        fscanf(dataset, "%c", &vacio);
        fscanf(dataset, "%d", &vivienda.swimming_pool);
        fscanf(dataset, "%c", &vacio);
        fscanf(dataset, "%d", &vivienda.terrace);
        fscanf(dataset, "%c", &vacio);
        fscanf(dataset, "%d", &vivienda.clase);
        fscanf(dataset, "%c", &vacio);

        insertar_vivienda(&edificio, vivienda);
        j = 0;
    }
    fclose(dataset);

    recorrer_lista(&edificio);

    ListaViviendas copia = crear_lista();

    int opcion_menu;
    do{
        printf("\n===== MENU PRINCIPAL =====\n");
        printf("1. Evaluar 80-20 (automatico): No normalizado, normalizado y normalizado con Wilson (k=1, k=3, k=mejor k)\n");
        printf("2. Clasificar una vivienda nueva\n");
        printf("3. Tabla de evolucion (automatico)\n");
        printf("0. Salir\n");
        printf("Selecciona una opcion: ");

        scanf("%d", &opcion_menu);
        while (opcion_menu < 0 || opcion_menu > 3) {
            printf("Error: opcion no valida. Selecciona entre 0 y 3: ");
            scanf("%d", &opcion_menu);
        }

        if (opcion_menu >= 1 && opcion_menu <= 3) {
            liberar_lista(&copia);
            copia = copiar_lista(&edificio);
        }

        if(opcion_menu == 1){
            mezclar_viviendas(copia.datos, copia.total_viviendas);

            int total_entrenamiento = copia.total_viviendas * 80 / 100;
            int total_prueba = copia.total_viviendas - total_entrenamiento;

            printf("\n\n\n\n====EVALUACION====\n");
            printf("Total vivienda: %d\n", copia.total_viviendas);
            printf("Entrenamiento: %d\n", total_entrenamiento);
            printf("Prueba: %d\n", total_prueba);

            // Evaluacion SIN normalizar
            printf("\n\n\n\n--- PRUEBA SIN NORMALIZAR (K = 1) ---\n");
            float aciertos_sin_norm_k1 = evaluar_modelo(copia.datos, total_entrenamiento, total_entrenamiento, copia.total_viviendas, 1, 1);

            printf("\n\n\n\n--- PRUEBA SIN NORMALIZAR (K = 3) ---\n");
            float aciertos_sin_norm_k3 = evaluar_modelo(copia.datos, total_entrenamiento, total_entrenamiento, copia.total_viviendas, 3, 1);

            printf("\n\n\n\n--- PRUEBA SIN NORMALIZAR (K = Mejor K) ---");
            int k_sin_norm = elegir_mejor_k(copia.datos, total_entrenamiento);
            float aciertos_sin_norm = evaluar_modelo(copia.datos, total_entrenamiento, total_entrenamiento, copia.total_viviendas, k_sin_norm, 1);

            float min[3];
            float max[3];
            normalizar_dataset(copia.datos, total_entrenamiento, min, max);

            for (int i = total_entrenamiento; i < copia.total_viviendas; i++) {
                normalizar_vivienda_usuario(copia.datos, i, min, max);
            }

            //evaluar con K = 1
            printf("\n\n\n\n--- PRUEBA NORMALIZADO SIN WILSON (K = 1) ---\n");
            float aciertos1 = evaluar_modelo(copia.datos, total_entrenamiento, total_entrenamiento, copia.total_viviendas, 1, 1);

            printf("\n\n\n\n--- PRUEBA NORMALIZADO SIN WILSON (K = 3) ---\n");
            float aciertos3 = evaluar_modelo(copia.datos, total_entrenamiento, total_entrenamiento, copia.total_viviendas, 3, 1);

            //evaluar con mejor K
            printf("\n\n\n\n--- PRUEBA NORMALIZADO SIN WILSON (K = Mejor K) ---");
            int mejor_k = elegir_mejor_k(copia.datos, total_entrenamiento);
            float aciertos2 = evaluar_modelo(copia.datos, total_entrenamiento, total_entrenamiento, copia.total_viviendas, mejor_k, 1);

            ListaViviendas copia_K3 = copiar_lista(&copia);

            //evaluar con WILSON
            int mejor_k_wilson;
            if (mejor_k == 1) {
                mejor_k_wilson = 3;
            }
            else {
                mejor_k_wilson = mejor_k;
            }

            printf("\n\n\n\n--- PRUEBA NORMALIZADO CON WILSON (K = %d) ---", mejor_k);
            int evaluacion_limpias = algoritmo_wilson(copia.datos, total_entrenamiento, copia.total_viviendas, mejor_k_wilson);
            copia.total_viviendas = evaluacion_limpias + total_prueba;

            float aciertos4 = evaluar_modelo(copia.datos, evaluacion_limpias, evaluacion_limpias, copia.total_viviendas, mejor_k, 1);

            printf("\n\n\n\n--- PRUEBA NORMALIZADO CON WILSON (K = 3) ---");
            int evaluacion_limpias3 = algoritmo_wilson(copia_K3.datos, total_entrenamiento, copia_K3.total_viviendas, 3);
            copia_K3.total_viviendas = evaluacion_limpias3 + total_prueba;

            float aciertos5 = evaluar_modelo(copia_K3.datos, evaluacion_limpias3, evaluacion_limpias3, copia_K3.total_viviendas, 3, 1);

            printf("\n\n\n\n==== RESULTADOS SIN NORMALIZAR ====\n");
            printf("K-NN con K = 1: %.3f%%\n", aciertos_sin_norm_k1);
            printf("K-NN con K = 3: %.3f%%\n", aciertos_sin_norm_k3);
            printf("K-NN con K = %d: %.3f%%\n", k_sin_norm, aciertos_sin_norm);
            printf("\n==== RESULTADOS NORMALIZADOS SIN WILSON ====\n");
            printf("K-NN con K = 1: %.3f%%\n", aciertos1);
            printf("K-NN con K = 3: %.3f%%\n", aciertos3);
            printf("K-NN con K = %d: %.3f%%\n", mejor_k, aciertos2);
            printf("\n==== RESULTADOS NORMALIZADOS CON WILSON ====\n");
            printf("K-NN con K = 3: %.3f%%\n", aciertos5);
            printf("K-NN con K = %d: %.3f%%\n\n\n\n", mejor_k, aciertos4);
            liberar_lista(&copia_K3);
        }

        else if(opcion_menu == 2){
            float min[3];
            float max[3];
            normalizar_dataset(copia.datos, copia.total_viviendas, min, max);

            printf("\nIntroduce el el valor de K: ");
            scanf(" %d", &k);
            while (k < 1 || k > copia.total_viviendas) {
                printf("Error: K debe estar entre 1 y %d. Intentalo de nuevo: ", copia.total_viviendas);
                scanf(" %d", &k);
            }

            vivienda = crear_nueva_vivienda();
            insertar_vivienda(&copia, vivienda);

            normalizar_vivienda_usuario(copia.datos, copia.total_viviendas-1, min, max);
            vecino resultado = adivinar_clase(copia.datos, copia.total_viviendas-1, k, copia.total_viviendas-1);

            eliminar_vivienda(&copia, copia.total_viviendas-1);

            printf("\nLa vivienda mas proxima es la numero: %d\n", resultado.indice);
            printf("Distancia minima = %.6f\n", resultado.distancia);
            if (resultado.clase == 0){
                printf("Prediccion: Clase 0 - GAMA ECONOMICA / BASICA\n");
                printf("(Piso funcional, con caracteristicas asociadas a precios accesibles en el municipio)\n\n\n\n");
            }
            else if (resultado.clase == 1){
                printf("Prediccion: Clase 1 - GAMA MEDIA\n");
                printf("(Piso con prestaciones estandar, acorde a la media del municipio)\n\n\n\n");
            }
            else {
                printf("Prediccion: Clase 2 - GAMA ALTA / PREMIUM\n");
                printf("(Piso de alto confort, con extras y caracteristicas superiores a las de su municipio)\n\n\n\n");
            }
        }
        else if(opcion_menu == 3){
            mezclar_viviendas(copia.datos, copia.total_viviendas);

            int total_entrenamiento = copia.total_viviendas * 80 / 100;
            float min[3], max[3];

            normalizar_dataset(copia.datos, total_entrenamiento, min, max);
            for (int i = total_entrenamiento; i < copia.total_viviendas; i++) {
                normalizar_vivienda_usuario(copia.datos, i, min, max);
            }

            int porcentajes[5] = {20, 40, 60, 80, 100};
            int valores_k[8] = {1, 3, 5, 7, 9, 11, 13, 15};

            printf("\n\n\n\n==== TABLA DE EVOLUCION (EXACTITUD %% Y TIEMPO) ====\n");
            printf("Train\tN_train\t");
            for (int j = 0; j < 8; j++) {
                printf("K=%d\t", valores_k[j]);
            }
            printf("Tiempo(s)\n");
            printf("-----------------------------------------------------------------------------------------\n");

            for (int p = 0; p < 5; p++) {
                int n_subtrain = total_entrenamiento * porcentajes[p] / 100;
                printf("%d%%\t%d\t", porcentajes[p], n_subtrain);

                clock_t inicio_tiempo = clock();
                for (int j = 0; j < 8; j++) {
                    float acc = evaluar_modelo(copia.datos, n_subtrain, total_entrenamiento, copia.total_viviendas, valores_k[j], 0);
                    printf("%.2f\t", acc);
                }
                clock_t final_tiempo = clock();

                float tiempo = (float)(final_tiempo - inicio_tiempo) / CLOCKS_PER_SEC;
                printf("%.3f\n", tiempo);
            }
            printf("\n\n\n");
        }

    }while(opcion_menu != 0);

    liberar_lista(&edificio);
    liberar_lista(&copia);
    return 0;
}