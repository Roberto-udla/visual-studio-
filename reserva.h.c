#ifndef reserva.h
#define reserva.h

// Estructura Reserva
typedef struct {
    int numero;           // Número de reserva 
    char cliente[41];     // Nombre del cliente 
    int personas;         // Cantidad de personas 
    float precioDia;      // Precio por día 
} Reserva;

// Prototipos de funciones
void registrarReserva(Reserva *r, int numReserva);
void mostrarReservas(Reserva *reservas, int cantidad);
float calcularGananciaTotal(Reserva *reservas, int cantidad);
void encontrarMinMax(Reserva *reservas, int cantidad, int *indiceMin, int *indiceMax);
int validarNumero(int min, int max);
int validarNombre(char *nombre);
float validarPrecio();

#endif
