#include <stdio.h>                  // Para usar printf.
#include <stdlib.h>                 // Para usar atoi y exit.
#include <signal.h>                 // Para signal, SIGALRM y sig_atomic_t.
#include <unistd.h>                 // Para usar alarm y pause.

volatile sig_atomic_t tiempo;       // Variable global para que el manejador vea los segundos restantes.

void mi_manejador(int num_senal) {  // Se ejecuta automáticamente cuando llega SIGALRM.
    if (tiempo > 0) {               // Reviso si todavía quedan segundos en la cuenta.
        printf("Faltan %d segundos...\n", tiempo); // Muestro cuántos segundos faltan.
        tiempo--;                   // Le resto 1 al tiempo.
        alarm(1);                   // Vuelvo a armar la alarma para dentro de 1 segundo.
    } else {                        // Cuando ya llegó a 0
        printf("BOOM\n");           // Imprimo BOOM.
        exit(0);                    // Cierro el programa.
    }
}

int main(int argc, char *argv[]) {  // Recibe los argumentos que escribo en la terminal.
    if (argc < 2) {                 // Si olvidé pasar el número de segundos...
        printf("Falta el tiempo\n"); // Aviso que falta el argumento.
        return 1;                   // Salgo del programa.
    }

    tiempo = atoi(argv[1]);         // Paso el argumento de texto a número entero.

    signal(SIGALRM, mi_manejador);  // Conectamos SIGALRM a nuestra función.
    alarm(1);                       // Primera alarma en 1 segundo.

    while (1) {                     // Bucle para que el programa no termine antes de tiempo.
        pause();                    // El proceso se queda dormido hasta que llegue una señal.
    }

    return 0;                       
}
