# SPE01_Paucar_Valery
#EJERCICIO 1
Primer Comit
### 1. ¿En qué momento exacto del reto su proceso pasó del estado Running a Asleep?
Cuando el programa ya leyó el número que le pasé para poder ejecutarlo, guardó ese tiempo y armó la primera alarma, por lo que entra en bucle con `pause()`, es justo ahí en que se llama a `pause()` el proceso pasa de estar en Running a Asleep, porque se queda esperando  y no hace nada hasta que le llega la señal de alarma. 
### 2. ¿Qué ocurre si elimina la línea `alarm(1)` de dentro de la función manejadora? ¿Por qué sucede esto?
Si quito `alarm(1)` de dentro de la función manejadora, el programa solo mostrará el primer mensaje después de un segundo y luego se quedará esperando sin continuar, porque la alarma solo se ejecuta una vez y al quitar esta línea ya no se programa otra alarma para que el programa siga contando hasta llegar a imprimir "BOOM".
### 3. ¿Por qué cree que es necesario declarar la variable global como `volatile`?
Porque esta variable puede cambiar cuando se ejecuta la función que recibe la señal, al usar `volatile` se indica que su valor puede ser modificado en cualquier momento, evitando que el programa utilice su valor anterior y permitiendo que reconozca los cambios correctamente.
### 4. ¿Qué diferencia fundamental existe entre usar `sleep()` y usar `alarm()` + `pause()`?
La diferencia más importante es que `sleep()` permite detener el programa durante un tiempo determinado de forma sencilla, mientras que al utilizar `alarm()` + `pause()`, se programa una alarma que envía una señal y despierta al proceso cuando llegue el momento, además permite ejecutar una función cada vez que se recibe una señal, teniendo mayor control sobre lo que hace el programa.
