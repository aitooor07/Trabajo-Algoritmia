#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "calculo_vivienda.h"

//La vivienda pedida por el usuario, el se encarga de meter los dasto por el teclado (menos clase).
void crear_nueva_vivienda(vivienda*edificio,int total_viviendas){
    int sig = 0;
    char vacio;
    printf("¿Tiene aire acondicionado? (1 = si, 0 = no): ");
    scanf("%d",&edificio[total_viviendas].air_conditioner);
    printf("¿Tiene balcon? (1 = Si, 0 = No): ");
    scanf("%d",&edificio[total_viviendas].balcony);
    printf("Introduce el numero de baños: ");
    scanf("%f",&edificio[total_viviendas].bath_num);
    printf("¿Tiene armarios empotrados? (1 = Si, 0 = No): ");
    scanf("%d",&edificio[total_viviendas].built_in_wardrobe);
    printf("¿Tiene chimenea? (1 = Si, 0 = No): ");
    scanf("%d",&edificio[total_viviendas].chimney);
    printf("¿Tiene jardin? (1 = Si, 0 = No): ");
    scanf("%d",&edificio[total_viviendas].garden);
    scanf("%c", &vacio);
    printf("Introduce el municipio donde se encuentra la vivienda: ");
    while ((scanf("%c", &vacio) == 1) && (vacio != '\n') && sig < 99){
        edificio[total_viviendas].loc_city[sig] = vacio;
        sig++;
    }
    edificio[total_viviendas].loc_city[sig] = '\0';
    printf("Introduce los metros cuadrados de la vivienda: ");
    scanf("%f",&edificio[total_viviendas].m2_real);
    printf("Introduce el numero de habitaciones: ");
    scanf("%f",&edificio[total_viviendas].room_num);
    printf("¿Tiene trastero? (1 = Si, 0 = No): ");
    scanf("%d",&edificio[total_viviendas].storage_room);
    printf("¿Tiene piscina? (1 = Si, 0 = No): ");
    scanf("%d",&edificio[total_viviendas].swimming_pool);
    printf("¿Tiene terraza? (1 = Si, 0 = No): ");
    scanf("%d",&edificio[total_viviendas].terrace);
    edificio[total_viviendas].clase = 0;
}

// Normalizamos las variables no booleanas y numericas para dar el mismo peso a todo.
void normalizar_dataset(vivienda *edificio, int total_viviendas, float min[3], float max[3]){
    min[0] = max[0] = edificio[0].bath_num;
    min[1] = max[1] = edificio[0].m2_real;
    min[2] = max[2] = edificio[0].room_num;
    for (int a = 1; a < total_viviendas; a++){
        if(min[0] > edificio[a].bath_num) {
            min[0] = edificio[a].bath_num;
        }
        if(max[0] < edificio[a].bath_num) {
            max[0] = edificio[a].bath_num;
        }

        if(min[1] > edificio[a].m2_real) {
            min[1] = edificio[a].m2_real;
        }
        if(max[1] < edificio[a].m2_real) {
            max[1] = edificio[a].m2_real;
        }

        if(min[2] > edificio[a].room_num) {
            min[2] = edificio[a].room_num;
        }
        if(max[2] < edificio[a].room_num) {
            max[2] = edificio[a].room_num;
        }
    }
    
    for (int a = 0; a < total_viviendas; a++){
        if(max[0] - min[0] != 0){
            edificio[a].bath_num = (edificio[a].bath_num - min[0]) / (max[0] - min[0]);
        }
        if(max[1] - min[1] != 0){
            edificio[a].m2_real = (edificio[a].m2_real - min[1]) / (max[1] - min[1]);
        }
        if(max[2] - min[2] != 0){
            edificio[a].room_num = (edificio[a].room_num - min[2]) / (max[2] - min[2]);
        }
    }
}
// Normalizamos la vivienda del usuario con los mismo minimo y maximo del dataset.
void normalizar_vivienda_usuario(vivienda *edificio, int total_viviendas, float min[3], float max[3]){
    if(max[0] - min[0] != 0){
        edificio[total_viviendas].bath_num = (edificio[total_viviendas].bath_num - min[0]) / (max[0] - min[0]);
    }
    if(max[1] - min[1] != 0){
        edificio[total_viviendas].m2_real = (edificio[total_viviendas].m2_real - min[1]) / (max[1] - min[1]);
    }
    if(max[2] - min[2] != 0){
        edificio[total_viviendas].room_num = (edificio[total_viviendas].room_num - min[2]) / (max[2] - min[2]);
    }
}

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
int adivinar_clase(vivienda *edificio,int total_de_casas, int k, int casa_a_probar){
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
            pos = encontrarMax(cercanos,k);
        }
    }

    for (actual = 0; actual < k; actual++){
        if (cercanos[actual].clase < 0 || cercanos[actual].clase > 2) {
            return -1;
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

    for (int i = 0; i < k; i++){
        int clase = cercanos[i].clase;
        if (votos[clase] == max_votos){
            if (pos_min == -1 || cercanos[i].distancia < cercanos[pos_min].distancia){
                pos_min = i;
            }
        }
    }
    int c_final = cercanos[pos_min].clase;

    return c_final;
}

void mezclar_viviendas(vivienda *edificio, int total_viviendas){
    srand(42);// Semilla fija 
    for (int i = total_viviendas - 1; i > 0; i--){
        int j = rand() % (i + 1); //rand() crea un numero aleatorio
                                    //(i+1) son las posiciones posibles para el intercambio
                                    //% devuelve el resto
        vivienda aux = edificio[i];
        edificio[i] = edificio[j];
        edificio[j] = aux;
    }
}

float evaluar_modelo(vivienda *edificio, int n_train, int total_viv, int k){
    int n_test = total_viv - n_train;
    int aciertos = 0;
    int matriz[3][3] = {0};
    int clase_act;
    float porcentaje;

    for (int i = n_train; i < total_viv;i++){
        clase_act = adivinar_clase(edificio ,n_train ,k , i);
        matriz[edificio[i].clase][clase_act]++;
        if (edificio[i].clase == clase_act){
            aciertos++;
        }
    }
    porcentaje = ((float)aciertos/n_test) * 100;

    printf("La matriz de confusion se muestra acontinuacion:\n\n");
    for (int i = 0; i < 3;i++){
        for (int j = 0; j < 3;j++){
            printf("%d ",matriz[i][j]);
        }
        printf("\n");
    }

    printf("\n");
    printf("El numerode aciertos es %d ",aciertos);
    printf("y la exactitud es %.2f %%\n",porcentaje);

    return porcentaje;
}

int algoritmo_wilson(vivienda *edificio, int n_train, int total_viviendas, int k) {
    int *marcados = malloc(n_train * sizeof(int));
    for (int i=0; i<n_train; i++) {
        marcados[i] = 0;
    }
    int eliminados = 0;
    int n_test = total_viviendas - n_train;

    for (int i=0; i<n_train; i++) {
        if (edificio[i].clase != adivinar_clase(edificio,n_train, k, i)) {
            marcados[i] = 1;
            eliminados++;
        }
    }
    int n_train_new = n_train - eliminados;
    int j=0;
    for (int i=0; i<n_train; i++) {
        if (marcados[i] == 0) {
            edificio[j] = edificio[i];
            j++;
        }
    }
    for (int i=0; i<n_test; i++) {
        edificio[n_train_new + i] = edificio[n_train + i];
    }
    printf("\n=====Aplicado Wilson Correctamente=====\n");
    printf("Viviendas eliminadas: %d\n", eliminados);
    printf("Tamaño del dataset de entrenamiento de %d a %d viviendas\n", n_train, n_train_new);
    free(marcados);
    return n_train_new;
}

int main(){
    char vacio;
    char opcion;
    int total_viviendas = 0;
    int j = 0;
    int clase_simulada;
    int k;    
    vivienda *edificio = malloc(sizeof(vivienda));
    FILE *dataset = fopen("Casas_barcelona_modificado_sinprecios.csv", "r");

    if(dataset == NULL){
        printf("error al abrir el dataset");
        exit(1);
    }
    while(fscanf(dataset, "%c", &vacio) == 1){
        if(vacio == '\n'){
            break;
        }
    }

    while(fscanf(dataset, "%d", &edificio[total_viviendas].air_conditioner) == 1){
        fscanf(dataset, "%c", &vacio);
        fscanf(dataset, "%d", &edificio[total_viviendas].balcony);
        fscanf(dataset, "%c", &vacio);
        fscanf(dataset, "%f", &edificio[total_viviendas].bath_num);
        fscanf(dataset, "%c", &vacio);
        fscanf(dataset, "%d", &edificio[total_viviendas].built_in_wardrobe);
        fscanf(dataset, "%c", &vacio);
        fscanf(dataset, "%d", &edificio[total_viviendas].chimney);
        fscanf(dataset, "%c", &vacio);
        fscanf(dataset, "%d", &edificio[total_viviendas].garden);
        fscanf(dataset, "%c", &vacio);
        while((fscanf(dataset, "%c", &vacio) == 1) && (vacio != ';')){
            edificio[total_viviendas].loc_city[j] = vacio;
            j++;
        }
        edificio[total_viviendas].loc_city[j] = '\0';
        fscanf(dataset, "%f", &edificio[total_viviendas].m2_real);
        fscanf(dataset, "%c", &vacio);
        fscanf(dataset, "%f", &edificio[total_viviendas].room_num);
        fscanf(dataset, "%c", &vacio);
        fscanf(dataset, "%d", &edificio[total_viviendas].storage_room);
        fscanf(dataset, "%c", &vacio);
        fscanf(dataset, "%d", &edificio[total_viviendas].swimming_pool);
        fscanf(dataset, "%c", &vacio);
        fscanf(dataset, "%d", &edificio[total_viviendas].terrace);
        fscanf(dataset, "%c", &vacio);
        fscanf(dataset, "%d", &edificio[total_viviendas].clase);
        fscanf(dataset, "%c", &vacio);

        total_viviendas++;
        j = 0;
        edificio = realloc(edificio,(total_viviendas+1)*sizeof(vivienda));
    }
    fclose(dataset);
    
    int opcion_menu;
    do{
        printf("\n===== MENU PRINCIPAL =====\n");
        printf("1. Evaluar K-NN\n");
        printf("2. Clasificar una vivienda nueva\n");
        printf("0. Salir\n");
        printf("Selecciona una opcion: ");

        scanf("%d", &opcion_menu);

        if(opcion_menu == 1){
            mezclar_viviendas(edificio, total_viviendas);

            int total_entrenamiento = total_viviendas*80/100;
            int total_prueba = total_viviendas - total_entrenamiento;
            
            printf("====EVALUACION====\n");
            printf("Total vivienda: %d\n", total_viviendas);
            printf("Entrenamiento: %d\n", total_entrenamiento);
            printf("Prueba: %d\n", total_prueba);

            float min[3];
            float max[3];
            normalizar_dataset(edificio,total_entrenamiento,min,max);
            
            for (int i = total_entrenamiento; i < total_viviendas; i++) {
                normalizar_vivienda_usuario(edificio, i, min, max);
            }
            
            //evaluar con K = 1
            int k1 = 1;
            float aciertos1 = evaluar_modelo(edificio, total_entrenamiento, total_viviendas, k1);

            //evaluar con K = 3
            int k2 = 3;
            float aciertos2 = evaluar_modelo(edificio, total_entrenamiento, total_viviendas, k2);

            //evaluar con WILSON
            int k3 = 3;
            int evaluacion_limpias = algoritmo_wilson(edificio, total_entrenamiento, total_viviendas, k3);

            //llamar con viviendas_limpias
            int k4 = 3;
            float aciertos4 = evaluar_modelo(edificio, evaluacion_limpias, evaluacion_limpias + total_prueba, k4);

            printf("\n==== RESULTADOS SIN WILSON ====\n");
            printf("K-NN con K = 1: %.3f%%\n", aciertos1);
            printf("K-NN con K = 3: %.3f%%\n", aciertos2);
            printf("\n==== RESULTADOS CON WILSON ====\n");
            printf("K-NN con K = 3: %.3f%%\n", aciertos4);

        }
        else if(opcion_menu == 2){
            float min[3];
            float max[3];
            normalizar_dataset(edificio,total_viviendas,min,max);

            opcion = 'S';
            while ((opcion == 's') || (opcion == 'S')){
                printf("Introduce el valor de la muestra (el valor de K): ");
                scanf(" %d", &k);
                crear_nueva_vivienda(edificio,total_viviendas);
                normalizar_vivienda_usuario(edificio,total_viviendas,min,max);
                clase_simulada = adivinar_clase(edificio,total_viviendas, k, total_viviendas);

                if (clase_simulada == 0){
                    printf("\nEl algoritmo clasifica la vivienda en: GAMA ECONÓMICA / BÁSICA\n");
                    printf("(Piso funcional, con características asociadas a precios accesibles en el municipio)\n");
                }
                else if (clase_simulada == 1){
                    printf("\nEl algoritmo clasifica la vivienda en: GAMA MEDIA\n");
                    printf("(Piso con prestaciones estándar, acorde a la media del municipio)\n");
                }
                else {
                    printf("\nEl algoritmo clasifica la vivienda en: GAMA ALTA / PREMIUM\n");
                    printf("(Piso de alto confort, con extras y características superiores a las de su municipio)\n");
                }
                printf("\nQuiere comparar una nueva vivienda?(S/N)");
                scanf(" %c",&opcion);
            }
        }

    }while(opcion_menu != 0);
    free(edificio);
    return 0;
}
