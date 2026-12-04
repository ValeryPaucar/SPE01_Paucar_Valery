#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

// Variable global para controlar la cuenta regresiva
volatile LONG tiempo = 0;

// Función manejadora que se ejecuta cada vez que vence el temporizador
VOID CALLBACK mi_manejador(LPVOID lpArgToCompletionRoutine, DWORD dwTimerLowValue, DWORD dwTimerHighValue) {
    (void)lpArgToCompletionRoutine;
    (void)dwTimerLowValue;
    (void)dwTimerHighValue;

    if (tiempo > 0) {
        printf("Faltan %ld segundos...\n", tiempo);
        tiempo--;
    } else {
        printf("BOOM\n");
        exit(0);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s <segundos>\n", argv[0]);
        return 1;
    }

    int inicial = atoi(argv[1]);
    if (inicial <= 0) {
        fprintf(stderr, "Por favor ingrese un numero entero positivo.\n");
        return 1;
    }

    tiempo = inicial;

    // 1. Creamos el temporizador del sistema operativo
    HANDLE hTimer = CreateWaitableTimer(NULL, FALSE, NULL);
    if (hTimer == NULL) {
        fprintf(stderr, "Error al crear el temporizador.\n");
        return 1;
    }

    // 2. Configuramos el tiempo inicial (en intervalos de 100 nanosegundos; negativo = tiempo relativo)
    LARGE_INTEGER liDueTime;
    liDueTime.QuadPart = -10000000LL; // 1 segundo

    // 3. Activamos el temporizador para que se repita cada 1000 ms (1 segundo) y llame a mi_manejador
    if (!SetWaitableTimer(hTimer, &liDueTime, 1000, mi_manejador, NULL, FALSE)) {
        fprintf(stderr, "Error al configurar el temporizador.\n");
        CloseHandle(hTimer);
        return 1;
    }

    // 4. Bucle principal: suspende el proceso (estado Asleep) hasta que el temporizador envíe la alerta
    while (1) {
        SleepEx(INFINITE, TRUE);
    }

    CloseHandle(hTimer);
    return 0;
}