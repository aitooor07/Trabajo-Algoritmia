#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include "knn.h"

// Compara mediante la formula de distancia euclidea que tan iguales son dos vivienda (cuanto menor es la distancia más parecidas son)
float distacia_euclidea(vivienda vivienda1, vivienda vivienda2){
    int k;
    float distancia;

    distancia = pow((vivienda1.air_conditioner - vivienda2.air_conditioner),2);
    distancia += pow((vivienda1.balcony - vivienda2.balcony),2);
    distancia += pow((vivienda1.bath_num - vivienda2.bath_num),2);
    distancia += pow((vivienda1.built_in_wardrobe - vivienda2.built_in_wardrobe),2);
    distancia += pow((vivienda1.chimney - vivienda2.chimney),2);
    distancia += pow((vivienda1.garden - vivienda2.garden),2);
    distancia += pow((vivienda1.m2_real - vivienda2.m2_real),2);
    distancia += pow((vivienda1.room_num - vivienda2.room_num),2);
    distancia += pow((vivienda1.storage_room - vivienda2.storage_room),2);
    distancia += pow((vivienda1.swimming_pool - vivienda2.swimming_pool),2);
    distancia += pow((vivienda1.terrace - vivienda2.terrace),2);

    k = 0;
    while ((vivienda1.loc_city[k] != '\0') && (vivienda2.loc_city[k] != '\0') && (vivienda2.loc_city[k] == vivienda1.loc_city[k])){
        k += 1;
    }
    if (!((vivienda1.loc_city[k] == '\0') && (vivienda2.loc_city[k] == '\0'))){
        distancia += 1;
    }

    distancia = sqrt(distancia);

    return distancia;
}

int encontrarMax(vecino *cercanos, int k){
    int pos_max = 0;

    for (int l = 1; l < k; l++){
        if (cercanos[pos_max].distancia < cercanos[l].distancia){
            pos_max = l;
        }
    }
    return pos_max;
}

// Compara la vivienda del usuario con todas las demas viviendas segun su distancia euclidea (asignando la clase a la nueva vivienda)
vecino adivinar_clase(vivienda *edificio,int total_de_casas, int k, int casa_a_probar){
    int pos;
    int actual = 0;
    int vecinos_guardados = 0;
    float distancia;
    vecino cercanos[k];
    int votos[3] = {0,0,0};

    while (actual < total_de_casas && vecinos_guardados < k) {
        if (actual != casa_a_probar) {
            cercanos[vecinos_guardados].distancia = distacia_euclidea(edificio[actual], edificio[casa_a_probar]);
            cercanos[vecinos_guardados].clase = edificio[actual].clase;
            cercanos[vecinos_guardados].indice = actual;
            vecinos_guardados++; 
        }
        actual++;
    }

    pos = encontrarMax(cercanos,k);

    for (; actual < total_de_casas; actual++){
        if (actual==casa_a_probar){
            continue;
        }
        distancia = distacia_euclidea(edificio[actual],edificio[casa_a_probar]); 
        if (cercanos[pos].distancia > distancia){
            cercanos[pos].distancia = distancia;
            cercanos[pos].clase = edificio[actual].clase;
            cercanos[pos].indice = actual;
            pos = encontrarMax(cercanos,k);
        }
    }

    for (actual = 0; actual < k; actual++){
        if (cercanos[actual].clase < 0 || cercanos[actual].clase > 2) {
            vecino error = {-1, -1, -1};
            return error;
        }
        votos[cercanos[actual].clase]++;
    }

    int max_votos = votos[0];
    int pos_min = -1;
    
    for (int i = 1; i < 3; i++){
        if (votos[i] > max_votos){
            max_votos = votos[i];
        }
    }

    int mas_cercano = 0;
    for (int i = 0; i < k; i++) {
        int clase = cercanos[i].clase;
        if (votos[clase] == max_votos) {
            if (pos_min == -1 || cercanos[i].distancia < cercanos[pos_min].distancia) {
                pos_min = i;
            }
        }
        if (cercanos[i].distancia < cercanos[mas_cercano].distancia) {
            mas_cercano = i;
        }
    }
    vecino resultado;
    resultado.clase = cercanos[pos_min].clase;       
    resultado.distancia = cercanos[mas_cercano].distancia; 
    resultado.indice = cercanos[mas_cercano].indice;       

    return resultado;
}


float evaluar_modelo(vivienda *edificio, int n_train, int inicio, int fin, int k, int mostrar_matriz){
    int n_eval = fin - inicio;
    if (n_eval <= 0) {
        return 0;
    }

    int aciertos = 0;
    int matriz[3][3] = {0};
    int clase_act;
    float porcentaje;

    for (int i = inicio; i < fin; i++){
        clase_act = adivinar_clase(edificio, n_train, k, i).clase;
        if (edificio[i].clase >= 0 && edificio[i].clase <= 2 && clase_act >= 0 && clase_act <= 2) {
            matriz[edificio[i].clase][clase_act]++;
        }
        if (edificio[i].clase == clase_act){
            aciertos++;
        }
    }
    porcentaje = ((float)aciertos / n_eval) * 100;

    if (mostrar_matriz == 1) {
        printf("===== Matriz de confusion =====\n\n");
        printf("\tPred 0\tPred 1\tPred 2\n");
        printf("-------------------------------\n");
        for (int i = 0; i < 3; i++){
            printf("Real %d\t", i);
            for (int j = 0; j < 3; j++){
                printf("%d\t", matriz[i][j]);
            }
            printf("\n");
        }
        printf("\n");
        printf("El numero de aciertos es %d ", aciertos);
        printf("y la exactitud es %.2f%%\n", porcentaje);

        int tp;
        int fn;
        int fp;
        int tn;

        printf("\nMetricas por clase:\n");
        for (int clase = 0; clase < 3; clase++) {

            tp = matriz[clase][clase];
            fn = 0;
            fp = 0;
            tn = 0;

            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    if (i == clase && j != clase) {
                        fn = fn + matriz[i][j];
                    }
                    else if (i != clase && j == clase) {
                        fp = fp + matriz[i][j];
                    }
                    else if (i != clase && j != clase) {
                        tn = tn + matriz[i][j];
                    }
                }
            }

            float sens = 0;
            float espec = 0;
            float f1 = 0;

            if (tp + fn > 0) {
                sens = (float)tp / (tp + fn);
            }
            if (tn + fp > 0) {
                espec = (float)tn / (tn + fp);
            }
            if (2*tp + fp + fn > 0) {
                f1 = (float)(2 * tp) / (2*tp + fp + fn);
            }

            printf("Clase %d -> Sensibilidad: %.3f | Especificidad: %.3f | F1: %.3f\n", clase, sens, espec, f1);          
        }
    }
    return porcentaje;
}

int algoritmo_wilson(vivienda *edificio, int n_train, int total_viviendas, int k) {
    int *marcados = malloc(n_train * sizeof(int));
    if (marcados == NULL) {
        printf("Error: no se pudo reservar memoria en Wilson.\n");
        exit(1);
    }
    for (int i = 0; i < n_train; i++) {
        marcados[i] = 0;
    }

    int eliminados = 0;
    int total_clase[3] = {0, 0, 0};
    int elim_clase[3] = {0, 0, 0};
    int n_test = total_viviendas - n_train;

    for (int i = 0; i < n_train; i++) {
        int c = edificio[i].clase;
        if (c >= 0 && c <= 2) {
            total_clase[c]++;
        }

        if (c != adivinar_clase(edificio, n_train, k, i).clase) {
            marcados[i] = 1;
            eliminados++;
            if (c >= 0 && c <= 2) {
                elim_clase[c]++;
            }
        }
    }

    int n_train_new = n_train - eliminados;
    int j = 0;
    for (int i = 0; i < n_train; i++) {
        if (marcados[i] == 0) {
            edificio[j] = edificio[i];
            j++;
        }
    }
    for (int i = 0; i < n_test; i++) {
        edificio[n_train_new + i] = edificio[n_train + i];
    }

    printf("\n===== Aplicado Wilson Correctamente =====\n");
    printf("Viviendas eliminadas: %d\n", eliminados);
    printf("Tamano del dataset de entrenamiento de %d a %d viviendas\n", n_train, n_train_new);
    for (int c = 0; c < 3; c++) {
        float pct = 0;
        if (total_clase[c] > 0) {
            pct = (float)elim_clase[c] * 100 / total_clase[c];
        }
        printf("Clase %d: %d -> %d (eliminadas: %d, %.2f%%)\n",
               c, total_clase[c], total_clase[c] - elim_clase[c], elim_clase[c], pct);
    }

    free(marcados);
    return n_train_new;
}

int elegir_mejor_k(vivienda *edificio, int n_train) {
    int mejor_k = 1;
    float mejor_exactitud = -1;

    printf("\n==== BUSCANDO MEJOR K ====\n");

    for (int k = 1; k <= 15 && k < n_train; k = k + 2) {
        float exactitud = evaluar_modelo(edificio, n_train, 0, n_train, k, 0);
        printf("K = %2d -> Exactitud en entrenamiento: %.2f%%\n", k, exactitud);

        if (exactitud > mejor_exactitud) {
            mejor_exactitud = exactitud;
            mejor_k = k;
        }
    }
    printf("Mejor K elegida: %d (%.2f%%)\n", mejor_k, mejor_exactitud);
    return mejor_k;
}

void tabla_evolucion(vivienda *edificio, int total_viviendas) {
    mezclar_viviendas(edificio, total_viviendas);

    int total_entrenamiento = total_viviendas * 80 / 100;
    float min[3], max[3];

    normalizar_dataset(edificio, total_entrenamiento, min, max);
    for (int i = total_entrenamiento; i < total_viviendas; i++) {
        normalizar_vivienda_usuario(edificio, i, min, max);
    }

    int porcentajes[5] = {20, 40, 60, 80, 100};
    int valores_k[8] = {1, 3, 5, 7, 9, 11, 13, 15};

    printf("\n==== TABLA DE EVOLUCION (EXACTITUD %% Y TIEMPO) ====\n");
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
            float acc = evaluar_modelo(edificio, n_subtrain, total_entrenamiento, total_viviendas, valores_k[j], 0);
            printf("%.2f\t", acc);
        }
        clock_t final_tiempo = clock();

        float tiempo = (float)(final_tiempo - inicio_tiempo) / CLOCKS_PER_SEC;
        printf("%.3f\n", tiempo);
    }
}