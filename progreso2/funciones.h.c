#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <stdio.h>

#define MAX_CLIENTE 40
#define N_RESERVAS 3

typedef struct {
    int numero;                    // 100-999 
    char cliente[MAX_CLIENTE + 1]; // hasta 40 chars
    int personas;                  //1-6 
    float precioDia;               // > 0 
} Reserva;

//Prototipos
void registrarReserva(Reserva *r, Reserva arr[], int count);
void mostrarReservas(const Reserva arr[], int n);
float calcularGananciaTotal(const Reserva arr[], int n);
void encontrarMinMax(const Reserva arr[], int n, int *minIdx, int *maxIdx);
int validarNombre(const char *s);
int numeroUnico(int numero, const Reserva arr[], int count);

#endif // FUNCIONES_H 