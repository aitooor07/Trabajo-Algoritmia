# Trabajo-Algoritmia
**Autores:** Aitor, Oihan y Martin. 

**Dataset:** *https://www.kaggle.com/datasets/thedevastator/spanish-housing-dataset-location-size-price-and*

## 1. Objetivo
Hemos decidido llevar a cabo, utilizando un dataset de viviendas de la ciudad de Barcelona, un modelo que predecirá si un piso es una "Ganga" (Clase 0), tiene un "Precio Justo" (Clase 1) o está "Sobrevalorado" (Clase 2) dependiendo de las caracteristicas de la casa. Para ello implementaremos el Algoritmo de los k-vecinos-más-cercanos (K-NN) utilizando una estructura de datos dinámica y un algoritmo voraz.

## 2. Procesamiento del Dataset para nuestro objetivo
Originalmente, el dataset contenia mucha informacion que no nos era de utilidad, y algunos datos que habia que modificar para llevar acabo nuestra labor.
### 2.1 Asignacion de clases 
- Primero, hemos calculado el precio por metro cuadrado de cada vivienda (`precio`/`m2_real`)(`=I2/H2`)
- Segundo, hemos calculado usando la funcion promedio.si la media de precio por metro cuadrdado por cada loc_city (`=PROMEDIO.SI(G:G; G2; N:N`)
- Por último se ha asignado la clase a cada vivienda dividiendo el precio del metro cuadrado del piso, con el medio del barrio (`=SI(N2/O2 < 0,80; 0; SI(N2/O2 > 1,20; 2; 1))`):
  - **0 (Ganga):** Un precio medio por metro cuadrado un 20% inferior o más a la media.
  - **1 (Precio Justo):** Un precio medio por metro cuadrado entre un 20% superior o inferior a la media.
  - **2 (Sobrevalorado):** Un precio medio por metro cuadrado un 20% superior o más a la media.

### 2.2 Variables no utilizadas
Hemos eliminado las variables que estaban vacías o tenían demasiados registros nulos. `ground_size`, `kitchen`, `unfurnished`, `loc_street`, `construct_date`, `heating`, `lift`, `loc_district` y `orientation`. Además de aquellas que no eran utilies por tener texto sin utilidad, ser un id, o tener informacion que no podiamos tratar o ya incluida en otras columnas: `ad_description`, `ad_last_update`, `obtention_date`, `house_id`, `loc_full`, `energetic_certif`, `floor`, `condition`, `loc_zone` y `m2_useful`

### 2.3 Variables utilizadas
- **Numericas (normalizar):** `m2_real`, `room_num` y `bath_num`
- **Booleanas (o hay o no hay (1,0)):** `air_conditioner`, `balcony`, `garden`, `storage_room`, `swimming pool`, `terrace`, `chimeney` y `built_in_wardroble`.
- **Localización:** `loc_city`
  
