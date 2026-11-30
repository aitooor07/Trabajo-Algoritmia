#ifndef CALCULO_VIVIENDA_H
#define CALCULO_VIVIENDA_H

typedef struct {
    int air_conditioner;
    int balcony;
    float bath_num;
    int built_in_wardrobe;
    int chimney;
    int garden;
    char loc_city[100];
    float m2_real;
    float room_num;
    int storage_room;
    int swimming_pool;
    int terrace;
    int clase;
} vivienda;

typedef struct {
    vivienda *datos;
    int total_viviendas;
} ListaViviendas;

ListaViviendas crear_lista();

void insertar_vivienda(ListaViviendas *lista, vivienda v);

void eliminar_vivienda(ListaViviendas *lista, int pos);

void recorrer_lista(ListaViviendas *lista);

ListaViviendas copiar_lista(ListaViviendas *origen);

void liberar_lista(ListaViviendas *lista);

vivienda crear_nueva_vivienda();

void normalizar_dataset(vivienda *edificio, int total_viviendas, float min[3], float max[3]);

void normalizar_vivienda_usuario(vivienda *edificio, int total_viviendas, float min[3], float max[3]);

void mezclar_viviendas(vivienda *edificio, int total_viviendas);

#endif