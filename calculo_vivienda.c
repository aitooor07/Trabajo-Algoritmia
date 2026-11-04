#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int air_conditioner;
    int	balcony;
    float bath_num;
    int	built_in_wardrobe;
    int	chimney;
    int	garden;
    char loc_city[100];
    float m2_real;
    float room_num;
    int	storage_room;
    int	swimming_pool;
    int	terrace;
    int clase;
}vivienda;

void normalizar(vivienda *edificio,int n){
    float min1 = edificio[0].bath_num;
    float max1 = edificio[0].bath_num;
    float min2 = edificio[0].m2_real;
    float max2 = edificio[0].m2_real;
    float min3 = edificio[0].room_num;
    float max3 = edificio[0].room_num;
    for (int a=1;a < n;a++){
        if(min1 > edificio[a].bath_num){
            min1 = edificio[a].bath_num;
        }
        if(max1 < edificio[a].bath_num){
            max1 = edificio[a].bath_num;
        }
        if(min2 > edificio[a].m2_real){
            min2 = edificio[a].m2_real;
        }
        if(max2 < edificio[a].m2_real){
            max2 = edificio[a].m2_real;
        }
        if(min3 > edificio[a].room_num){
            min3 = edificio[a].room_num;
        }
        if(max3 < edificio[a].room_num){
            max3 = edificio[a].room_num;
        }
    }
    for (int a=0;a < n;a++){
        if(max1 - min1 != 0){
            edificio[a].bath_num = (edificio[a].bath_num - min1) / (max1 - min1);
        }
        if(max2 - min2 != 0){
            edificio[a].m2_real = (edificio[a].m2_real - min2) / (max2 - min2);
        }
        if(max3 - min3 != 0){
            edificio[a].room_num = (edificio[a].room_num - min3) / (max3 - min3);
        }
    }
}



int main(){
    char vacio;
    FILE *dataset = fopen("Casas_barcelona_modificado.csv", "r");
    if(dataset == NULL){
        printf("error al abrir el dataset");
        exit(1);
    }
    while(fscanf(dataset, "%c", &vacio) == 1){
        if(vacio == '\n'){
            break;
        }
    }
    int i = 0;
    int j = 0;
    vivienda *edificio = malloc(sizeof(vivienda));

    while(fscanf(dataset, "%d", &edificio[i].air_conditioner) == 1){
        fscanf(dataset, "%c", &vacio);
        fscanf(dataset, "%d", &edificio[i].balcony);
        fscanf(dataset, "%c", &vacio);
        fscanf(dataset, "%f", &edificio[i].bath_num);
        fscanf(dataset, "%c", &vacio);
        fscanf(dataset, "%d", &edificio[i].built_in_wardrobe);
        fscanf(dataset, "%c", &vacio);
        fscanf(dataset, "%d", &edificio[i].chimney);
        fscanf(dataset, "%c", &vacio);
        fscanf(dataset, "%d", &edificio[i].garden);
        fscanf(dataset, "%c", &vacio);
        while(fscanf(dataset, "%c", &vacio) != ','){
            edificio[i].loc_city[j] = vacio;
            j++;
        }
        fscanf(dataset, "%f", &edificio[i].m2_real);
        fscanf(dataset, "%c", &vacio);
        fscanf(dataset, "%f", &edificio[i].room_num);
        fscanf(dataset, "%c", &vacio);
        fscanf(dataset, "%d", &edificio[i].storage_room);
        fscanf(dataset, "%c", &vacio);
        fscanf(dataset, "%d", &edificio[i].swimming_pool);
        fscanf(dataset, "%c", &vacio);
        fscanf(dataset, "%d", &edificio[i].terrace);
        fscanf(dataset, "%c", &vacio);

        i++;
        j = 0;
        edificio = malloc((i+1)*sizeof(vivienda));
    }
    fclose(dataset);
    normalizar(edificio,i);
    
    
    
    return 0;
}
