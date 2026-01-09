#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include "funciones.h"
#include <stdio.h>
#include "funciones.h"
#ifndef FUNCIONES_H
#define FUNCIONES_H

typedef struct {
    int numero;            // 100 - 999
    char cliente[40];      // Solo letras y espacios
    int personas;          // 1 - 6
    float precioDia;       // > 0
} Reserva;

int validarNumero(int n);
int validarPersonas(int p);
int validarPrecio(float precio);
int validarNombre(char nombre[]);

void ingresarReserva(Reserva *r);
void mostrarReservas(Reserva *r, int n);
float calcularGananciaTotal(Reserva *r, int n);
int obtenerMinPrecio(Reserva *r, int n);
int obtenerMaxPrecio(Reserva *r, int n);

#endif


int main(){

    Reserva reservas[3];

    printf("=== SISTEMA DE RESERVAS - PLAYA SOL Y ARENA ===\n");

    for(int i = 0; i < 3; i++){
        printf("\n--- Reserva %d ---\n", i+1);
        ingresarReserva(&reservas[i]);
    }

    mostrarReservas(reservas, 3);

    float total = calcularGananciaTotal(reservas, 3);
    int idxMin = obtenerMinPrecio(reservas, 3);
    int idxMax = obtenerMaxPrecio(reservas, 3);

    printf("\n=== RESUMEN DE GANANCIAS ===\n\n");
    printf("Ganancia total: $%.2f\n\n", total);

    printf("Reserva con MINIMA ganancia:\n");
    printf("Numero: %d | Cliente: %s | Precio: $%.2f\n\n",
           reservas[idxMin].numero, reservas[idxMin].cliente, reservas[idxMin].precioDia);

    printf("Reserva con MAXIMA ganancia:\n");
    printf("Numero: %d | Cliente: %s | Precio: $%.2f\n\n",
           reservas[idxMax].numero, reservas[idxMax].cliente, reservas[idxMax].precioDia);

    printf("¡Gracias por usar el sistema!\n");

    return 0;
}

int validarNumero(int n){
    return (n >= 100 && n <= 999);
}

int validarPersonas(int p){
    return (p >= 1 && p <= 6);
}

int validarPrecio(float precio){
    return (precio > 0);
}

int validarNombre(char nombre[]){
    for (int i = 0; nombre[i] != '\0'; i++){
        if (!isalpha(nombre[i]) && nombre[i] != ' ')
            return 0;
    }
    return 1;
}

void ingresarReserva(Reserva *r){
    do {
        printf("Ingrese numero (100-999): ");
        scanf("%d", &r->numero);
    } while (!validarNumero(r->numero));

    do {
        printf("Ingrese nombre: ");
        fflush(stdin);
        fgets(r->cliente, 40, stdin);
        r->cliente[strcspn(r->cliente, "\n")] = '\0';
    } while (!validarNombre(r->cliente));

    do {
        printf("Ingrese personas (1-6): ");
        scanf("%d", &r->personas);
    } while (!validarPersonas(r->personas));

    do {
        printf("Ingrese precio/dia: ");
        scanf("%f", &r->precioDia);
    } while (!validarPrecio(r->precioDia));
}

void mostrarReservas(Reserva *r, int n){
    printf("\n=== RESERVAS REGISTRADAS ===\n\n");

    for(int i = 0; i < n; i++){
        printf("Numero: %d | Cliente: %s | Personas: %d | Precio: $%.2f\n",
               r[i].numero, r[i].cliente, r[i].personas, r[i].precioDia);
    }
}

float calcularGananciaTotal(Reserva *r, int n){
    float total = 0;
    for(int i = 0; i < n; i++){
        total += r[i].precioDia;
    }
    return total;
}

int obtenerMinPrecio(Reserva *r, int n){
    int idx = 0;
    for(int i = 1; i < n; i++){
        if(r[i].precioDia < r[idx].precioDia)
            idx = i;
    }
    return idx;
}

int obtenerMaxPrecio(Reserva *r, int n){
    int idx = 0;
    for(int i = 1; i < n; i++){
        if(r[i].precioDia > r[idx].precioDia)
            idx = i;
    }
    return idx;
}
