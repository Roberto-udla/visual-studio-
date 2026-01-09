#ifndef BIBLIOTECA_H
#define BIBLIOTECA_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>


#define MAX_LIBROS 10
#define MAX_TITULO 100
#define MAX_AUTOR  50


typedef struct {
    int id;
    char titulo[MAX_TITULO];
    char autor[MAX_AUTOR];
    int año;
    char estado[15];
} Libro;


extern Libro biblioteca[MAX_LIBROS];
extern int contadorLibros;

void menuPrincipal(void);
void registrarLibro(void);
void mostrarLibros(void);
void buscarLibro(void);
void actualizarEstado(void);
void eliminarLibro(void);

int validarID(int id);
void limpiarBuffer(void);
void pausar(void);

#endif