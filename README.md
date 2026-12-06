# Trabajo Algoritmia
**Autores:** Aitor Garmendia, Oihan Hernaz y Martín Ayesa. 

**Dataset:** *https://www.kaggle.com/datasets/thedevastator/spanish-housing-dataset-location-size-price-and*
**Presentación:** https://docs.google.com/presentation/d/1yqzHhIJ3inEbcZMDgr0XOWdj5KtGifSaMku0XF9UIVY/edit?usp=sharing

## 1. Objetivo
Hemos decidido llevar a cabo, utilizando un dataset de viviendas de la ciudad de Barcelona, un sistema de tasación que decidirá si un piso es "Gama Económica / Básica" (Clase 0), si es "Gama Estándar" (Clase 1) o "Gama Premium / Alta" (Clase 2) dependiendo de las características de la vivienda en el municipio en el que está.

## 2. Procesamiento del Dataset para nuestro objetivo
Originalmente, el dataset contenía mucha información que no nos era de utilidad, y algunos datos que había que modificar para llevar a cabo nuestra labor.
### 2.1 Asignación de clases 
- Primero, hemos calculado el precio por metro cuadrado de cada vivienda (`precio`/`m2_real`) (`=I2/H2`).
- Segundo, hemos calculado usando la función `PROMEDIO.SI` la media de precio por metro cuadrado por cada `loc_city` (`=PROMEDIO.SI(G:G; G2; N:N)`).
- Por último, se ha asignado la clase a cada vivienda dividiendo el precio del metro cuadrado del piso entre la media del municipio (`=SI(N2/O2 < 0,80; 0; SI(N2/O2 > 1,20; 2; 1))`):
  - **0 (Gama Económica / Básica):** Un precio medio por metro cuadrado un 20% inferior o más a la media.
  - **1 (Gama Estándar):** Un precio medio por metro cuadrado entre un 20% superior o inferior a la media.
  - **2 (Gama Premium / Alta):** Un precio medio por metro cuadrado un 20% superior o más a la media.

### 2.2 Variables no utilizadas
Hemos eliminado las variables que estaban vacías o tenían demasiados registros nulos: `ground_size`, `kitchen`, `unfurnished`, `loc_street`, `construct_date`, `heating`, `lift`, `loc_district` y `orientation`. Además de aquellas que no eran útiles por tener texto sin utilidad, ser un id, o tener información que no podíamos tratar o ya incluida en otras columnas: `ad_description`, `ad_last_update`, `obtention_date`, `house_id`, `loc_full`, `energetic_certif`, `floor`, `condition`, `loc_zone` y `m2_useful`.

### 2.3 Variables utilizadas
- **Numéricas (normalizar):** `m2_real`, `room_num` y `bath_num`.
- **Booleanas (o hay o no hay: 1, 0):** `air_conditioner`, `balcony`, `garden`, `storage_room`, `swimming_pool`, `terrace`, `chimney` y `built_in_wardrobe`.
- **Localización:** `loc_city`.

## 3. Funciones y acciones del programa
### 3.1 `calculo_vivienda.c`
- **crear_lista:** Función que crea una `ListaViviendas` con `datos` a `NULL` y `total_viviendas` a `0`.
- **insertar_vivienda:** Acción que añade una nueva vivienda al final del array dinámico.
- **eliminar_vivienda:** Acción que elimina del array la vivienda en la posición introducida (`pos`).
- **recorrer_lista:** Función que recorre la lista de viviendas, mostrando por pantalla el n.º total de viviendas y de viviendas por clase.
- **copiar_lista:** Dada una lista de viviendas, se encarga de generar una nueva exactamente igual que la dada.
- **liberar_lista:** Pone a `0` a `total_viviendas` y libera la memoria dinámica del array poniéndola a `NULL`.
- **crear_nueva_vivienda:** Función que se encarga de pedir al usuario las características de su vivienda y guardarlas en un `struct vivienda`.
- **normalizar_dataset:** Acción cuya funcionalidad es normalizar las variables numéricas del dataset (almacenando los `min` y `max` para normalizar otras viviendas pedidas).
- **normalizar_vivienda_usuario:** Acción que normaliza una nueva vivienda dada por el usuario (o de las del 20% de test) utilizando los `min` y `max` de `normalizar_dataset`.
- **mezclar_viviendas:** Se encarga de mezclar el dataset con una semilla fija (`srand(42)`).

### 3.2 `knn.c`
- **distacia_euclidea:** Compara mediante la fórmula de distancia euclídea qué tan iguales son dos viviendas (cuanto menor es la distancia más parecidas son).
- **encontrarMax:** Encuentra el número máximo de un vector de tamaño `k`.
- **adivinar_clase:** Compara la vivienda del usuario con todas las demás viviendas según su distancia euclídea (asignando la clase a la nueva vivienda y dando datos de la vivienda más parecida, su distancia euclídea e índice).
- **evaluar_modelo:** Función que se encarga de evaluar nuestro algoritmo K-NN devolviendo la exactitud de este (porcentaje) y además dando la posibilidad (poniendo `1`) de imprimir su matriz de confusión, exactitud, número de aciertos, sensibilidad, especificidad y F1 por pantalla.
- **algoritmo_wilson:** Función que se encarga de, dado un dataset, marcar primero las viviendas en las que lo predicho y su clase real no concuerdan, para más tarde ser eliminadas y compactar el dataset para que no queden huecos.
- **elegir_mejor_k:** Función que, usando `evaluar_modelo` sin imprimir por pantalla (poniendo `0`), va probando valores de `k` impares del `1` al `15` y elige el que mejor exactitud tiene.

## 4. Funcionamiento del programa
El programa, nada más iniciarlo, muestra por pantalla un resumen del dataset (`recorrer_lista`) y a continuación te muestra un menú con las 4 opciones que tienes para elegir:
- **1.** Evaluar 80-20 (no normalizado, normalizado y normalizado con Wilson)
- **2.** Clasificar una vivienda nueva
- **3.** Tabla de evolución
- **0.** Salir

La primera y la tercera de ellas son automáticas. La primera lleva a cabo un análisis del rendimiento del algoritmo K-NN y del impacto de Wilson sobre las viviendas que ya existen en el dataset (dividiendo el dataset en 80-20). Mostrará por pantalla todos los pasos que hace usando `evaluar_modelo` con el parámetro de imprimir en `1`. Así probará `k=1`, `k=3` y `k=mejor_k` (usando la función `elegir_mejor_k`) para el dataset sin normalizar, normalizado y aplicando Wilson.

Por otro lado, la tercera opción se trata de una tabla que se construye siendo las filas los distintos tamaños del dataset de entrenamiento (el 80% del dataset anterior dividido en porcentajes del 20% al 100% de 20 en 20) y las columnas distintos valores de `k` del `1` al `15`. Así, las celdas serán la exactitud que da en el test con ese tamaño de entrenamiento y esa `k`. Además, la última columna mostrará con `clock` cuánto tiempo ha tardado en calcular todo ello.

Por último, la opción 2 es para añadir una nueva vivienda por teclado donde el usuario introduce los datos de su vivienda y el programa le asignará una clase y le dirá qué vivienda es la más parecida y a qué distancia euclídea se encuentra. Asimismo, el `0` es para salir del programa.

## 5. Compilación y ejecución
Copia y pega esto en tu terminal (abre la terminal donde quieres que se te descargue el programa; por ejemplo, si la abres en el escritorio se te descargarán los `.c`, `.h` y el dataset en el escritorio):
```bash
git clone https://github.com/aitooor07/Trabajo-Algoritmia.git
```
Una vez que se te haya descargado, haces:
```bash
cd Trabajo-Algoritmia
```
Y ya ejecutas este comando para compilar y ejecutar el programa:
```bash
gcc -Wall -Wextra main.c calculo_vivienda.c knn.c -lm -o tasacion
./tasacion
```
  
