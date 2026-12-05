# Trabajo Algoritmia
**Autores:** Aitor Garmendia, Oihan Hernaz y Martin Ayesa. 

**Dataset:** *https://www.kaggle.com/datasets/thedevastator/spanish-housing-dataset-location-size-price-and*
**Presentación:** https://docs.google.com/presentation/d/1yqzHhIJ3inEbcZMDgr0XOWdj5KtGifSaMku0XF9UIVY/edit?usp=sharing

## 1. Objetivo
Hemos decidido llevar a cabo, utilizando un dataset de viviendas de la ciudad de Barcelona, un sistema de tasación que decidirá si un piso es "Gama economica / Basica" (Clase 0), si es "Gama Estándar" (Clase 1) o "Gama Premium / Alta" (Clase 2) dependiendo de las características de la vivienda en el municipio en el que está.

## 2. Procesamiento del Dataset para nuestro objetivo
Originalmente, el dataset contenia mucha informacion que no nos era de utilidad, y algunos datos que habia que modificar para llevar acabo nuestra labor.
### 2.1 Asignacion de clases 
- Primero, hemos calculado el precio por metro cuadrado de cada vivienda (`precio`/`m2_real`)(`=I2/H2`)
- Segundo, hemos calculado usando la funcion promedio.si la media de precio por metro cuadrdado por cada loc_city (`=PROMEDIO.SI(G:G; G2; N:N`)
- Por último se ha asignado la clase a cada vivienda dividiendo el precio del metro cuadrado del piso, con el medio del barrio (`=SI(N2/O2 < 0,80; 0; SI(N2/O2 > 1,20; 2; 1))`):
  - **0 (Gama economica / Basica):** Un precio medio por metro cuadrado un 20% inferior o más a la media.
  - **1 (Gama Estándar):** Un precio medio por metro cuadrado entre un 20% superior o inferior a la media.
  - **2 (Gama Premium / Alta):** Un precio medio por metro cuadrado un 20% superior o más a la media.

### 2.2 Variables no utilizadas
Hemos eliminado las variables que estaban vacías o tenían demasiados registros nulos. `ground_size`, `kitchen`, `unfurnished`, `loc_street`, `construct_date`, `heating`, `lift`, `loc_district` y `orientation`. Además de aquellas que no eran utilies por tener texto sin utilidad, ser un id, o tener informacion que no podiamos tratar o ya incluida en otras columnas: `ad_description`, `ad_last_update`, `obtention_date`, `house_id`, `loc_full`, `energetic_certif`, `floor`, `condition`, `loc_zone` y `m2_useful`

### 2.3 Variables utilizadas
- **Numericas (normalizar):** `m2_real`, `room_num` y `bath_num`
- **Booleanas (o hay o no hay (1,0)):** `air_conditioner`, `balcony`, `garden`, `storage_room`, `swimming pool`, `terrace`, `chimeney` y `built_in_wardroble`.
- **Localización:** `loc_city`

## 3. Funciones y acciones del programa
### 3.1 calculo_vivienda.c
- **crear_lista:** Funcion que crea una ListaVivienda con datos a NULL y total_viviendas a 0
- **insertar_vivienda:** Acción que añade una nueva vivienda al final del array dinamico
- **eliminar_vivienda:** Acción que elimina del array la vivienda en la posicion introducida (pos)
- **recorrer_lista:** Función que recorre la lista de viviendas, mostrando por pantalla nº total de viviendas y de viviendas por clase.
- **copiar_lista:** Dada una lista de viviendas se encarga de generar una nueva exactamente igual que la dada.
- **liberar_lista:** Pone a 0 a total_viviendas y libera la memoria dinamica del array poneindola a NULL.
- **crear_nueva_vivienda:** Función que se encarga de pedir al usuario las caracteristicas de su vivienda y guardarlas en un struct vivienda.
- **normalizar_dataset:** Accion cuya funcionalidad es normalizar las variables numericas del dataset(almacenando los max y min para normlaizar otras viviendas pedidas).
- **normalizar_vivienda_usuario:** Acción que normliza un nueva vivienda dada por el usuario (o de las del 20% de test) utilizando los min y max del normalizar_dataset.
- **mezclar_viviendas:** Se encarga de mezclar el dataset con una semilla fija (srand(42)).

### 3.2 knn.c
- **distancia_euclidea:** Compara mediante la formula de distancia euclidea que tan iguales son dos vivienda (cuanto menor es la distancia más parecidas son).
- **encontrarMax:** Encuentra el numero maximo de un vector de tamaño k.
- **adivinar_clase:** Compara la vivienda del usuario con todas las demas viviendas segun su distancia euclidea (asignando la clase a la nueva vivienda y dando datos de la vivienda mas parecida, su distancia euclidea e indice).
- **evaluar_modelo:** Fucnion que se encarga de evaluar nuestro algoritmo knn devolviendo la exactitud de este (porcentaje) y ademas dando la posibilidad (poniendo 1) de imprimir su matriz de confusion, exactitud, numero de aciertos, sensiblidad, especificidad y f1 por pantalla.
- **algoritmo_wilson:** Funcion que se encarga de, dado un dataset, marcar primero las viviendas que lo predicho con su clase real no concuerdan, para mas tarde ser eliminadas y comapcatr el dataset para que no queden huecos.
- **elegir_mejor_k:** Funcion que usando evaluar_modelo sin lo de imprimir por pantalla (poniendo 0) va probando valores de k impares de 1 al 15 y elige el que mejor exactitud tiene.

## 4. Funcionamiento del programa
El programa nada mas iniciarlo muestra por pantalla un resumen del dataset (recorrer_lista), y acontinuación te muestra un menu con las 4 opciones que tienes para elegir:
- **1.** Evaluar 80-20 (no normalizado, normalizado y normalizado con Wilson)
- **2.** Clasificar una vivienda nueva
- **3.** Tabla de evolucion
- **0.** Salir
La primera y la tercerda de ellas son automaticas. La primera lleva a a cabo un analisis del rendimiento del algoritmo knn y del impacto del wilson sobre las viviendas que ya existen en el dataset (dividiendo el dataset en 80-20). Mostrara por pantalla todos los pasos que hace usando evaluar_modelo con el parametro de imprimir en 1. Asi probara k=1, k=3 y k=mejor k (usando la funcion de elegir_mejor_k) para el dataset sin normlaizar, normalizado y aplciado wilson. 
Por otro lado, la tercera opcion se trata de una tabla que se construye siendo las filas los distintos tamaños del dtaset de entrenamiento (el 80% del dataset aterior divido en porcentajes del 20-100% de 20 en 20) y las columnas distitnos valores de k del 1 al 15. Asi las celdas sera la exactitud que da en el teste con ese tamaño de entrenamiento y esa k. Además, la ultima columnas mostarra con clock cuanto tiempo a tardado en calcular todo ello.
Por ultimo, la opcion 2 es para añadir una nueva vivienda por teclado donde el usuario le da lso datos de su vivienda y el programa le asignara una clase y le dira que vivienda es la mas parecida y a que distancia euclidea se encuentra. Asi mismo el 0 es para salir del programa.

## 5. Compilacion y ejecucion
Copia y pega esto en tu terminal (abre la terminal en donde quieres que se te descargue el programa; por ejemplo, si lo abres en el escritorio se te descargaran los .c, .h y dataset en el escritorio):
```bash
git clone https://github.com/aitooor07/Trabajo-Algoritmia.git
```
una vez que se te haya descargado, haces:
```bash
cd Trabajo-Algoritmia
```
y ya ejecutas este comando para compilar y ejecutar el programa:
```bash
gcc -Wall -Wextra main.c calculo_vivienda.c knn.c -lm -o tasacion
./tasacion
```
  
