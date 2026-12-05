#include <stdio.h> 
#include <stdlib.h>
#include "calculo_vivienda.h"

ListaViviendas crear_lista() {
    ListaViviendas lista;
    lista.datos = NULL;
    lista.total_viviendas = 0;
    return lista;
}

void insertar_vivienda(ListaViviendas *lista, vivienda v) {
    lista->datos = realloc(lista->datos, (lista->total_viviendas+1) * sizeof(vivienda));
    if (lista->datos == NULL) {
        printf("Error: no se pudo ampliar la memoria de la lista.\n");
        exit(1);
    }

    lista->datos[lista->total_viviendas] = v;
    lista->total_viviendas++;
}

void eliminar_vivienda(ListaViviendas *lista, int pos) {
    if (pos < 0 || pos >= lista->total_viviendas) {
        printf("No puedes eliminar una vivienda en una posicion que no existe en la lisat actual\n");
        return;
    }

    for (int i = pos; i < lista->total_viviendas-1; i++) {
        lista->datos[i] = lista->datos[i+1];
    }
    lista->total_viviendas--;
}


void recorrer_lista(ListaViviendas *lista) {
    int clases[3] = {0, 0, 0};
    float porcentaje0;
    float porcentaje1;
    float porcentaje2;


    for (int i = 0; i < lista->total_viviendas; i++) {
        if (lista->datos[i].clase >= 0 && lista->datos[i].clase <= 2) {
            clases[lista->datos[i].clase]++;
        }
    }

    if (lista->total_viviendas > 0) {
        printf("\n==== RESUMEN DEL DATASET ====\n");
        printf("Total de viviendas: %d\n", lista->total_viviendas);
        printf("Atributos por vivienda: 12 (3 numericos, 8 booleanos, 1 string)\n");

        porcentaje0 = (float)(clases[0]*100) / lista->total_viviendas;
        porcentaje1 = (float)(clases[1]*100) / lista->total_viviendas;
        porcentaje2 = (float)(clases[2]*100) / lista->total_viviendas;

        printf("Clase 0 (Economica): %d (%.2f%%)\n", clases[0], porcentaje0);
        printf("Clase 1 (Estandar):  %d (%.2f%%)\n", clases[1], porcentaje1);
        printf("Clase 2 (Premium):   %d (%.2f%%)\n", clases[2], porcentaje2);
    }
    else {
        printf("No hay ninguna vivienda para recorrer en el dataset\n");
    }
}

ListaViviendas copiar_lista(ListaViviendas *origen) {
    ListaViviendas copia = crear_lista();

    for (int i = 0; i < origen->total_viviendas; i++) {
        insertar_vivienda(&copia, origen->datos[i]);
    }

    return copia;
}

void liberar_lista(ListaViviendas *lista) {
    free(lista->datos);
    lista->datos = NULL;
    lista->total_viviendas = 0;
}

vivienda crear_nueva_vivienda(){
    int sig = 0;
    char vacio;
    vivienda nueva;
    printf("¿Tiene aire acondicionado? (1 = si, 0 = no): ");
    scanf("%d",&nueva.air_conditioner);
    while (nueva.air_conditioner != 0 && nueva.air_conditioner != 1){
        printf("Error, introduce 1 (Si) o 0 (No): ");
        scanf("%d",&nueva.air_conditioner);
    }

    printf("¿Tiene balcon? (1 = Si, 0 = No): ");
    scanf("%d",&nueva.balcony);
    while (nueva.balcony != 0 && nueva.balcony != 1){
        printf("Error, introduce 1 (Si) o 0 (No): ");
        scanf("%d",&nueva.balcony);
    }

    printf("Introduce el numero de baños: ");
    scanf("%f",&nueva.bath_num);
    while (nueva.bath_num < 0){
        printf("Error, introduce un numero mayor o igual que 0: ");
        scanf("%f",&nueva.bath_num);
    }

    printf("¿Tiene armarios empotrados? (1 = Si, 0 = No): ");
    scanf("%d",&nueva.built_in_wardrobe);
    while (nueva.built_in_wardrobe != 0 && nueva.built_in_wardrobe != 1){
        printf("Error, introduce 1 (Si) o 0 (No): ");
        scanf("%d",&nueva.built_in_wardrobe);
    }

    printf("¿Tiene chimenea? (1 = Si, 0 = No): ");
    scanf("%d",&nueva.chimney);
    while (nueva.chimney != 0 && nueva.chimney != 1){
        printf("Error, introduce 1 (Si) o 0 (No): ");
        scanf("%d",&nueva.chimney);
    }

    printf("¿Tiene jardin? (1 = Si, 0 = No): ");
    scanf("%d",&nueva.garden);
    while (nueva.garden != 0 && nueva.garden != 1){
        printf("Error, introduce 1 (Si) o 0 (No): ");
        scanf("%d",&nueva.garden);
    }

    scanf("%c", &vacio);
    printf("Introduce el municipio donde se encuentra la vivienda: ");
    while ((scanf("%c", &vacio) == 1) && (vacio != '\n') && sig < 99){
        nueva.loc_city[sig] = vacio;
        sig++;
    }
    nueva.loc_city[sig] = '\0';
    printf("Introduce los metros cuadrados de la vivienda: ");
    scanf("%f",&nueva.m2_real);
    while (nueva.m2_real <= 0){
        printf("Error, introduce un numero mayor que 0: ");
        scanf("%f",&nueva.m2_real);
    }

    printf("Introduce el numero de habitaciones: ");
    scanf("%f",&nueva.room_num);
    while (nueva.room_num < 0){
        printf("Error, introduce un numero mayor o igual que 0: ");
        scanf("%f",&nueva.room_num);
    }

    printf("¿Tiene trastero? (1 = Si, 0 = No): ");
    scanf("%d",&nueva.storage_room);
    while (nueva.storage_room != 0 && nueva.storage_room != 1){
        printf("Error, introduce 1 (Si) o 0 (No): ");
        scanf("%d",&nueva.storage_room);
    }

    printf("¿Tiene piscina? (1 = Si, 0 = No): ");
    scanf("%d",&nueva.swimming_pool);
    while (nueva.swimming_pool != 0 && nueva.swimming_pool != 1){
        printf("Error, introduce 1 (Si) o 0 (No): ");
        scanf("%d",&nueva.swimming_pool);
    }

    printf("¿Tiene terraza? (1 = Si, 0 = No): ");
    scanf("%d",&nueva.terrace);
    while (nueva.terrace != 0 && nueva.terrace != 1){
        printf("Error, introduce 1 (Si) o 0 (No): ");
        scanf("%d",&nueva.terrace);
    }

    nueva.clase = 0;

    return nueva;
}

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