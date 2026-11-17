#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

//La clase vivienda para almacenar todos los datos que tenemos.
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

//La vivienda pedida por el usuario, el se encarga de meter los dasto por el teclado (menos clase).
void crear_nueva_vivienda(vivienda*edificio,int total_viviendas){
    int sig = 0;
    char vacio;
    printf("");
    scanf("%d",&edificio[total_viviendas].air_conditioner);
    printf("");
    scanf("%d",&edificio[total_viviendas].balcony);
    printf("");
    scanf("%f",&edificio[total_viviendas].bath_num);
    printf("");
    scanf("%d",&edificio[total_viviendas].built_in_wardrobe);
    printf("");
    scanf("%d",&edificio[total_viviendas].chimney);
    printf("");
    scanf("%d",&edificio[total_viviendas].garden);
    printf("");
    while ((scanf("%c", &vacio) == 1) && (vacio != '\n')){
        edificio[total_viviendas].loc_city[sig] = vacio;
        sig++;
    }
    edificio[total_viviendas].loc_city[sig] = '\0';
    printf("");
    scanf("%f",&edificio[total_viviendas].m2_real);
    printf("");
    scanf("%f",&edificio[total_viviendas].room_num);
    printf("");
    scanf("%d",&edificio[total_viviendas].storage_room);
    printf("");
    scanf("%d",&edificio[total_viviendas].swimming_pool);
    printf("");
    scanf("%d",&edificio[total_viviendas].terrace);
    edificio[total_viviendas].clase = 0;
    scanf(" %c", &opcion);
}

// Normalizamos las variables no booleanas y numericas para dar el mismo peso a todo.
void normalizar(vivienda *edificio,int total_viviendas){
    float min1 = edificio[0].bath_num;
    float max1 = edificio[0].bath_num;
    float min2 = edificio[0].m2_real;
    float max2 = edificio[0].m2_real;
    float min3 = edificio[0].room_num;
    float max3 = edificio[0].room_num;
    for (int a=1;a < total_viviendas - 1;a++){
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
    for (int a=0;a < total_viviendas;a++){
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

// Compara la vivienda del usuario con todas las demas viviendas segun su distancia euclidea (asignando la clase a la nueva vivienda)
int adivinar_clase(vivienda *edificio,int total_de_casas){
    int pos;
    int actual;
    float min;

    pos = 0;
    min = distacia_euclidea(edificio[0],edificio[total_de_casas]);

    for (actual = 1; actual < total_de_casas; actual++){
        if (min > distacia_euclidea(edificio[actual],edificio[total_de_casas])){
            min = distacia_euclidea(edificio[actual],edificio[total_de_casas]);
            pos = actual;
        }
    }

    return edificio[pos].clase;
}

int main(){
    char vacio;
    char opcion;
    int total_viviendas = 0;
    int j = 0;
    int clase_simulada;
    vivienda *edificio = malloc(sizeof(vivienda));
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
        while((fscanf(dataset, "%c", &vacio) == 1) && (vacio != ',')){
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

    opcion = 'S';
    while ((opcion == 's') || (opcion == 'S')){
        crear_nueva_vivienda(edificio,total_viviendas);
        normalizar(edificio,total_viviendas + 1);

        clase_simulada = adivinar_clase(edificio,total_viviendas);

        if (clase_simulada == 0){
            printf("El algoritmo ha decidido que el nuevo piso es una ganaga");
        }
        else if( clase_simulada == 1){
            printf("El algoritmo ha decidido que el nuevo piso esta bien de precio");
        }
        else{
            printf("El algoritmo ha decidido que el nuevo piso es muy caro");
        }
        printf("Quiere comparar una nueva vivienda?(S/N)");
        scanf("%c",&opcion);
    }
    free(edificio);
    return 0;
}
