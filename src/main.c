/*1)  En la estación de trenes de Ituzaingó se quiere actualizar el sistemas de elevación
 de barreras y el sensado de las mismas. Se tendrán dos sensores a 100m antes y después de
 la estación. Cada uno de estos sensores estará en 5v cuando no sense y mandarán un estado
 bajo cuando sense. Cuando se sense un tren deberá bajar la barrera haciendo un barrido de
 60º a 0º. Luego, cuando sense el segundo sensor deberán esperar 10 segundos para subir la
 barrera (barriendo de 0 a 60). Dichos sensores se encuentran ubicados entre los pines
 10 y 15 del puerto C.
 Para ello deberán hacer una librería para controlar el motor paso a paso que hace accionar
 a la barrera con las siguientes funciones:
-mPaP_Init()- Inicialización de los pines del motor paso a paso
-mPap_Steps()- Función en la que se ingresan los grados y el motor paso a paso se pondrán a
 dichos grados. Convirtiendo así el motor paso a paso en una suerte de servomotor.
Determinar el tipo de estructura de datos que ingresará por cada función. Tener en cuenta que
un paso de un motor paso a paso suele ser de 1.8º.
*/

#include "barrera.h"

