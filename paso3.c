#include <stdio.h>
#include <windows.h>

static volatile LONG alarma_disparada = 0;

VOID CALLBACK despertador(LPVOID lpArgToCompletionRoutine, DWORD dwTimerLowValue, DWORD dwTimerHighValue) {
    (void)lpArgToCompletionRoutine;
    (void)dwTimerLowValue;
    (void)dwTimerHighValue;

    printf("RIIING. Temporizador completado.\n");
    fflush(stdout);
    InterlockedExchange(&alarma_disparada, 1);
}

int main(void) {
    HANDLE timer = CreateWaitableTimerA(NULL, TRUE, NULL);
    if (timer == NULL) {
        printf("Error al crear el temporizador.\n");
        return 1;
    }

    LARGE_INTEGER due_time;
    due_time.QuadPart = -30000000LL; // 3 segundos

    printf("1. Entrando en estado Dormido...\n");
    fflush(stdout);

    if (!SetWaitableTimer(timer, &due_time, 0, despertador, NULL, FALSE)) {
        printf("Error al programar el temporizador.\n");
        CloseHandle(timer);
        return 1;
    }

    // Espera alertable para permitir que se ejecute la rutina APC/callback
    while (!InterlockedCompareExchange(&alarma_disparada, 0, 0)) {
        SleepEx(INFINITE, TRUE);
    }

    printf("2. La espera ha terminado. Saliendo del programa.\n");
    CloseHandle(timer);
    return 0;
}