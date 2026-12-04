# SPE01_Paucar_Valery
#EJERCICIO 1
Primer Comit
### 1. ¿En qué momento exacto del reto su proceso pasó del estado Running a Asleep?
El proceso ppasa de running a Asleep en el momento exacto e que se llama a 'pause()' dentro del bucle, tras haber leido el argumento de tiempo, guardado el contador y programando la primera alarma. Al invocar 'pause(', el proceso cede la CPU y queda bloqueado esperando la llegada de una señal
### 2. ¿Qué ocurre si elimina la línea `alarm(1)` de dentro de la función manejadora? ¿Por qué sucede esto?
### 3. ¿Por qué cree que es necesario declarar la variable global como `volatile`?
### 4. ¿Qué diferencia fundamental existe entre usar `sleep()` y usar `alarm()` + `pause()`?
