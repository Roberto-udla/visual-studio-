#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "funciones.h"

/* Lee una línea desde stdin y elimina el '\n' final si existe */
static void readLine(char *buf, int size) {
    if (fgets(buf, size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    buf[strcspn(buf, "\n")] = '\0';
}

int validarNombre(const char *s) {
    if (!s || s[0] == '\0') return 0;
    for (size_t i = 0; i < strlen(s); ++i) {
        if (!isalpha((unsigned char)s[i]) && s[i] != ' ') return 0;
    }
    return 1;
}

int numeroUnico(int numero, const Reserva arr[], int count) {
    for (int i = 0; i < count; ++i) {
        if (arr[i].numero == numero) return 0;
    }
    return 1;
}

void registrarReserva(Reserva *r, Reserva arr[], int count) {
    char buffer[128];
    int valido = 0;

    /* numero */
    do {
        printf("Ingrese número (100-999): ");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) continue;
        int num = atoi(buffer);
        if (num < 100 || num > 999) {
            printf("  -> Número inválido. Debe ser entre 100 y 999.\n");
            continue;
        }
        if (!numeroUnico(num, arr, count)) {
            printf("  -> Número ya registrado. Ingrese otro.\n");
            continue;
        }
        r->numero = num;
        valido = 1;
    } while (!valido);

    /* cliente */
    do {
        printf("Ingrese nombre: ");
        readLine(buffer, sizeof(buffer));
        if (!validarNombre(buffer)) {
            printf("  -> Nombre inválido. Solo letras y espacios, máximo %d caracteres.\n", MAX_CLIENTE);
            continue;
        }
        if ((int)strlen(buffer) > MAX_CLIENTE) {
            printf("  -> Excede longitud máxima (%d).\n", MAX_CLIENTE);
            continue;
        }
        strncpy(r->cliente, buffer, MAX_CLIENTE);
        r->cliente[MAX_CLIENTE] = '\0';
        break;
    } while (1);

    /* personas */
    do {
        printf("Ingrese personas (1-6): ");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) continue;
        int p = atoi(buffer);
        if (p < 1 || p > 6) {
            printf("  -> Valor inválido. Debe ser entre 1 y 6.\n");
            continue;
        }
        r->personas = p;
        break;
    } while (1);

    /* precioDia */
    do {
        printf("Ingrese precio/día: ");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) continue;
        float pr = (float)atof(buffer);
        if (pr <= 0.0f) {
            printf("  -> Precio inválido. Debe ser mayor a 0.\n");
            continue;
        }
        r->precioDia = pr;
        break;
    } while (1);
}

void mostrarReservas(const Reserva arr[], int n) {
    printf("=== RESERVAS REGISTRADAS ===\n");
    for (int i = 0; i < n; ++i) {
        printf("Número: %d | Cliente: %s | Personas: %d | Precio: $%.2f\n",
               arr[i].numero, arr[i].cliente, arr[i].personas, arr[i].precioDia);
    }
}

float calcularGananciaTotal(const Reserva arr[], int n) {
    float total = 0.0f;
    for (int i = 0; i < n; ++i) total += arr[i].precioDia;
    return total;
}

void encontrarMinMax(const Reserva arr[], int n, int *minIdx, int *maxIdx) {
    if (n <= 0) { *minIdx = *maxIdx = -1; return; }
    int imin = 0, imax = 0;
    for (int i = 1; i < n; ++i) {
        if (arr[i].precioDia < arr[imin].precioDia) imin = i;
        if (arr[i].precioDia > arr[imax].precioDia) imax = i;
    }
    *minIdx = imin;
    *maxIdx = imax;
}
