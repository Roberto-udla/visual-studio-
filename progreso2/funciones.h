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
