#ifndef KNN_H
#define KNN_H

#include "calculo_vivienda.h"

typedef struct {
    float distancia;
    int clase;
    int indice;
} vecino;

float distacia_euclidea(vivienda vivienda1, vivienda vivienda2);

int encontrarMax(vecino *cercanos, int k);

vecino adivinar_clase(vivienda *edificio, int total_de_casas, int k, int casa_a_probar);

float evaluar_modelo(vivienda *edificio, int n_train, int inicio, int fin, int k, int mostrar_matriz);

int algoritmo_wilson(vivienda *edificio, int n_train, int total_viviendas, int k);

int elegir_mejor_k(vivienda *edificio, int n_train);

void tabla_evolucion(vivienda *edificio, int total_viviendas);

#endif