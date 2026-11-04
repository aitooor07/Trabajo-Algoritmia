# Trabajo-Algoritmia
**Autores:** Aitor, Oihan y Martin. 

## 1. Objetivo
Hemos decidido llevar a cabo, utilizando un dataset inmobiliario de la ciudad de Barcelona, un modelo que predecirá si un piso es una "Ganga" (Clase 0), tiene un "Precio Justo" (Clase 1) o está "Sobrevalorado" (Clase 2) dependiendo de las caracteristicas de la casa. Para ello implementaremos el Algoritmo de los k-vecinos-más-cercanos (K-NN) utilizando una estructura de datos dinámica y un algoritmo voraz, aplicándolo a la resolución de un problema de clasificación real

## 2. Pre-procesamiento y Transformación de Datos
Originalmente, el dataset contenia mucha informacion que no nos era de utilidad, y algunos datos que habia que modificar para llevar acbo nuestra labor.
### 2.1 Asignacion de clases 
- Primero, hemos calculado el precio por metro cuadrado de cada vivienda (`precio`/`m2_real`)(`=I2/H2`)
- Segundo, hemos calculado usando la funcion promedio.si la media de precio por metrocuadrdado por cada loc_city (`=PROMEDIO.SI(G:G; G2; N:N`)
- Por último se ha asignado la clase a cada vivienda dividiendo el precio del metro cuadrado del piso, con el medio del barrio (`=SI(N2/O2 < 0,85; 0; SI(N2/O2 > 1,15; 2; 1))`):
  - **0 (Ganga):** Un precio medio por metro cuadrado un 20% inferior o más a la media.
  - **1 (Precio Justo):** Un precio medio por metro cuadrado entre un 20% superior o inferior a la media.
  - **2 (Sobrevalorado):** Un precio medio por metro cuadrado un 20% superior o más a la media.

### 2.2 Variables no utilizadas
Hemos eliminado las variables que estaban vacías o tenían demasiados registros nulos. `ground_size`, `kitchen`, `unfurnished`, `loc_street`, `construct_date`, `heating`, `lift`, `loc_district` y `orientation`. Además de aquellas que no eran utilies por tener texto sin utilidad, ser un id, o tener informacion que no podiamos tratar o ya incluida en otras columnas: `ad_description`, `ad_last_update`, `obtention_date`, `house_id`, `loc_full`, `energetic_certif`, `floor`, `condition`, `loc_zone` y `m2_useful`

### 2.3 Variables utilizadas
- **Numericas (normalizar):** `m2_real`, `room_num` y `bath_num`
- **Booleanas (o hay o no hay (1,0)):** `air_conditioner`, `balcony`, `garden`, `storage_room`, `swimming pool`, `terrace`, `chimeney` y `built_in_wardroble`.
- **Localización:** `loc_city`
  
