#include <stdio.h>
#include <windows.h>

int main(void) {
    HANDLE evento = CreateEventA(NULL, TRUE, FALSE, NULL);
    if (evento == NULL) {
        printf("Error al crear el evento en Windows.\n");
        return 1;
    }

    printf("1. Entrando en estado Dormido (Asleep / Wait)...\n");
    fflush(stdout);

    // Suspende el hilo indefinidamente hasta que el evento se active (o se cierre el proceso con Ctrl + C)
    WaitForSingleObject(evento, INFINITE);

    printf("Este mensaje nunca se mostrará.\n");

    CloseHandle(evento);
    return 0;
}