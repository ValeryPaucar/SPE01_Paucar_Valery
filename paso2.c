#include <stdio.h>
#include <windows.h>

int main(void) {
    HANDLE timer = CreateWaitableTimerA(NULL, TRUE, NULL);
    if (timer == NULL) {
        printf("Error al crear el temporizador.\n");
        return 1;
    }

    LARGE_INTEGER due_time;
    // Tiempo negativo en unidades de 100 nanosegundos indica tiempo relativo: -3s = -30,000,000
    due_time.QuadPart = -30000000LL;

    printf("1. Entrando en estado Dormido por 3 segundos...\n");
    fflush(stdout);

    if (!SetWaitableTimer(timer, &due_time, 0, NULL, NULL, FALSE)) {
        printf("Error al programar el temporizador.\n");
        CloseHandle(timer);
        return 1;
    }

    WaitForSingleObject(timer, INFINITE);

    // Al igual que en el paso 2 original, termina sin imprimir el mensaje 2
    CloseHandle(timer);
    return 0;
}