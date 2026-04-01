#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

// Función Collatz
void collatz(int num) {
    printf("Proceso hijo ejecutando Collatz:\n");

    while (num != 1) {
        printf("%d -> ", num);
        if (num % 2 == 0)
            num = num / 2;
        else
            num = 3 * num + 1;
    }
    printf("1\n");
}

int main(int argc, char *argv[]) {

    // Si recibe argumento → es el "hijo"
    if (argc == 2) {
        int num = atoi(argv[1]);
        collatz(num);
        return 0;
    }

    // Padre
    int num;
    printf("Ingrese un numero (<50): ");
    scanf("%d", &num);

    if (num <= 0 || num >= 50) {
        printf("Error: numero invalido\n");
        return 1;
    }

    // Preparar comando (ejecutar el mismo programa)
    char command[100];
    sprintf(command, "%s %d", argv[0], num);

    STARTUPINFO si;
    PROCESS_INFORMATION pi;

    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));

    // Crear proceso hijo
    if (!CreateProcess(
            NULL,
            command,
            NULL,
            NULL,
            FALSE,
            0,
            NULL,
            NULL,
            &si,
            &pi)) {

        printf("Error al crear proceso (%lu)\n", GetLastError());
        return 1;
            }

    printf("Padre esperando al hijo...\n");

    // Esperar al hijo (equivalente a wait)
    WaitForSingleObject(pi.hProcess, INFINITE);

    printf("Hijo terminó.\n");

    // Liberar recursos
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    return 0;
}