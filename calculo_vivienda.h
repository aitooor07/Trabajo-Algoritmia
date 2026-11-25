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

//para almacenar la distancia y la clase
typedef struct {
    float distancia;
    int clase;
}vecino;

void crear_nueva_vivienda(vivienda*edificio,int total_viviendas);

void normalizar_dataset(vivienda *edificio, int total_viviendas, float min[3], float max[3]);

void normalizar_vivienda_usuario(vivienda *edificio, int total_viviendas, float min[3], float max[3]);

float distacia_euclidea(vivienda vivienda1, vivienda vivienda2);

int encontrarMax(vecino *cercanos, int k);

int adivinar_clase(vivienda *edificio,int total_de_casas, int k, int casa_a_probar);

void mezclar_viviendas(vivienda *edificio, int total_viviendas);

float evaluar_modelo(vivienda *edificio, int n_train, int total_viv, int k);

int algoritmo_wilson(vivienda *edificio, int n_train, int total_viviendas, int k);

