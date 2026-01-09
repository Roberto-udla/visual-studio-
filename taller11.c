#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "biblioteca.h"


Libro biblioteca[MAX_LIBROS];
int contadorLibros = 0;

void menuPrincipal();
void registrarLibro();
void mostrarLibros();
void buscarLibro();
void actualizarEstado();
void eliminarLibro();
int validarID(int id);
void limpiarBuffer();
void pausar();

int main() {
    int opcion;
    
    do {
        menuPrincipal();
        printf("Seleccione una opcion: ");
        
        if (scanf("%d", &opcion) != 1) {
            limpiarBuffer();
            printf("\n[ERROR] Entrada invalida. Ingrese un numero.\n");
            pausar();
            continue;
        }
        limpiarBuffer();
        
        switch(opcion) {
            case 1:
                registrarLibro();
                break;
            case 2:
                mostrarLibros();
                break;
            case 3:
                buscarLibro();
                break;
            case 4:
                actualizarEstado();
                break;
            case 5:
                eliminarLibro();
                break;
            case 6:
                printf("\n=== Gracias por usar el Sistema de Biblioteca ===\n");
                break;
            default:
                printf("\n[ERROR] Opcion no valida. Intente nuevamente.\n");
                pausar();
        }
    } while(opcion != 6);
    
    return 0;
}

void menuPrincipal() {
    system("clear || cls");
    printf("\n");
    printf("\n");
    printf("   SISTEMA DE GESTION DE BIBLIOTECA        \n");
    printf("\n");
    printf("1. Registrar nuevo libro                \n");
    printf("2. Mostrar todos los libros             \n");
    printf("3. Buscar libro                         \n");
    printf("4. Actualizar estado de libro           \n");
    printf("5. Eliminar libro                       \n");
    printf("6. Salir                                \n");
    printf("\n");
    printf("Libros registrados: %d/%-2d               \n", contadorLibros, MAX_LIBROS);
    printf("\n\n");
}

void registrarLibro() {
    if (contadorLibros >= MAX_LIBROS) {
        printf("\n[ERROR] No se pueden registrar mas libros. Capacidad maxima alcanzada.\n");
        pausar();
        return;
    }
    
    Libro nuevoLibro;
    
    printf("\n=== REGISTRAR NUEVO LIBRO ===\n\n");
    

    do {
        printf("ID del libro: ");
        if (scanf("%d", &nuevoLibro.id) != 1 || nuevoLibro.id <= 0) {
            limpiarBuffer();
            printf("[ERROR] ID invalido. Debe ser un numero positivo.\n");
            continue;
        }
        limpiarBuffer();
        
        if (validarID(nuevoLibro.id)) {
            printf("[ERROR] El ID %d ya existe. Ingrese un ID diferente.\n", nuevoLibro.id);
        } else {
            break;
        }
    } while(1);
    
    printf("Titulo: ");
    fgets(nuevoLibro.titulo, MAX_TITULO, stdin);
    nuevoLibro.titulo[strcspn(nuevoLibro.titulo, "\n")] = 0; 
    
    if (strlen(nuevoLibro.titulo) == 0) {
        printf("[ERROR] El titulo no puede estar vacio.\n");
        pausar();
        return;
    }
    
    printf("Autor: ");
    fgets(nuevoLibro.autor, MAX_AUTOR, stdin);
    nuevoLibro.autor[strcspn(nuevoLibro.autor, "\n")] = 0;
    
    if (strlen(nuevoLibro.autor) == 0) {
        printf("[ERROR] El autor no puede estar vacio.\n");
        pausar();
        return;
    }
    
    printf("Año de publicacion: ");
    if (scanf("%d", &nuevoLibro.año) != 1 || nuevoLibro.año < 1000 || nuevoLibro.año > 2025) {
        limpiarBuffer();
        printf("[ERROR] Año invalido. Debe estar entre 1000 y 2025.\n");
        pausar();
        return;
    }
    limpiarBuffer();
    
    strcpy(nuevoLibro.estado, "Disponible");
    
    biblioteca[contadorLibros] = nuevoLibro;
    contadorLibros++;
    
    printf("\n[EXITO] Libro registrado correctamente!\n");
    pausar();
}

void mostrarLibros() {
    if (contadorLibros == 0) {
        printf("\n[INFO] No hay libros registrados en la biblioteca.\n");
        pausar();
        return;
    }
    
    printf("\n=== LISTA COMPLETA DE LIBROS ===\n\n");
    printf(".....................................................................................\n");
    printf(".  ID  .           TITULO               .        AUTOR         . AñO  .   ESTADO    .\n");
    printf(".....................................................................................\n");
    
    for (int i = 0; i < contadorLibros; i++) {
        printf(". %-4d . %-30.30s . %-20.20s . %-4d . %-11s .11\n",
               biblioteca[i].id,
               biblioteca[i].titulo,
               biblioteca[i].autor,
               biblioteca[i].año,
               biblioteca[i].estado);
    }
    
    printf(".....................................................................................\n");
    printf("\nTotal de libros: %d\n", contadorLibros);
    pausar();
}

void buscarLibro() {
    if (contadorLibros == 0) {
        printf("\n[INFO] No hay libros registrados para buscar.\n");
        pausar();
        return;
    }
    
    int opcionBusqueda;
    printf("\n=== BUSCAR LIBRO ===\n");
    printf("1. Buscar por ID\n");
    printf("2. Buscar por titulo\n");
    printf("Seleccione opcion: ");
    
    if (scanf("%d", &opcionBusqueda) != 1) {
        limpiarBuffer();
        printf("[ERROR] Opcion invalida.\n");
        pausar();
        return;
    }
    limpiarBuffer();
    
    int encontrado = 0;
    
    if (opcionBusqueda == 1) {
        int idBuscar;
        printf("Ingrese ID del libro: ");
        if (scanf("%d", &idBuscar) != 1) {
            limpiarBuffer();
            printf("[ERROR] ID invalido.\n");
            pausar();
            return;
        }
        limpiarBuffer();
        
        for (int i = 0; i < contadorLibros; i++) {
            if (biblioteca[i].id == idBuscar) {
                printf("\n=== LIBRO ENCONTRADO ===\n");
                printf("ID:     %d\n", biblioteca[i].id);
                printf("Titulo: %s\n", biblioteca[i].titulo);
                printf("Autor:  %s\n", biblioteca[i].autor);
                printf("Año:   %d\n", biblioteca[i].año);
                printf("Estado: %s\n", biblioteca[i].estado);
                encontrado = 1;
                break;
            }
        }
    } else if (opcionBusqueda == 2) {
        char tituloBuscar[MAX_TITULO];
        printf("Ingrese titulo del libro: ");
        fgets(tituloBuscar, MAX_TITULO, stdin);
        tituloBuscar[strcspn(tituloBuscar, "\n")] = 0;
        
        for (int i = 0; i < contadorLibros; i++) {
            if (strstr(biblioteca[i].titulo, tituloBuscar) != NULL) {
                if (!encontrado) {
                    printf("\n=== LIBROS ENCONTRADOS ===\n");
                }
                printf("\nID:     %d\n", biblioteca[i].id);
                printf("Titulo: %s\n", biblioteca[i].titulo);
                printf("Autor:  %s\n", biblioteca[i].autor);
                printf("Año:   %d\n", biblioteca[i].año);
                printf("Estado: %s\n", biblioteca[i].estado);
                printf("------------------------\n");
                encontrado = 1;
            }
        }
    } else {
        printf("[ERROR] Opcion no valida.\n");
        pausar();
        return;
    }
    
    if (!encontrado) {
        printf("\n[INFO] No se encontro ningun libro con ese criterio.\n");
    }
    pausar();
}

void actualizarEstado() {
    if (contadorLibros == 0) {
        printf("\n[INFO] No hay libros registrados.\n");
        pausar();
        return;
    }
    
    int idActualizar;
    printf("\n=== ACTUALIZAR ESTADO DE LIBRO ===\n");
    printf("Ingrese ID del libro: ");
    
    if (scanf("%d", &idActualizar) != 1) {
        limpiarBuffer();
        printf("[ERROR] ID invalido.\n");
        pausar();
        return;
    }
    limpiarBuffer();
    
            int encontrado = 0;
    for (int i = 0; i < contadorLibros; i++) {
        if (biblioteca[i].id == idActualizar) {
            printf("\nLibro: %s\n", biblioteca[i].titulo);
            printf("Estado actual: %s\n", biblioteca[i].estado);
            
            if (strcmp(biblioteca[i].estado, "Disponible") == 0) {
                strcpy(biblioteca[i].estado, "Prestado");
            } else {
                strcpy(biblioteca[i].estado, "Disponible");
            }
            
            printf("Nuevo estado: %s\n", biblioteca[i].estado);
            printf("\n[EXITO] Estado actualizado correctamente!\n");
            encontrado = 1;
            break;
        }
    }
    
    if (!encontrado) {
        printf("\n[ERROR] No se encontro un libro con ID %d.\n", idActualizar);
    }
    pausar();
}

void eliminarLibro() {
    if (contadorLibros == 0) {
        printf("\n[INFO] No hay libros registrados para eliminar.\n");
        pausar();
        return;
    }
    
    int idEliminar;
    printf("\n=== ELIMINAR LIBRO ===\n");
    printf("Ingrese ID del libro a eliminar: ");
    
    if (scanf("%d", &idEliminar) != 1) {
        limpiarBuffer();
        printf("[ERROR] ID invalido.\n");
        pausar();
        return;
    }
    limpiarBuffer();
    
    int encontrado = 0;
    for (int i = 0; i < contadorLibros; i++) {
        if (biblioteca[i].id == idEliminar) {
            printf("\nLibro a eliminar: %s\n", biblioteca[i].titulo);
            printf("Esta seguro? (S/N): ");
            
            char confirmacion;
            scanf("%c", &confirmacion);
            limpiarBuffer();
            
            if (toupper(confirmacion) == 'S') {
                
                for (int j = i; j < contadorLibros - 1; j++) {
                    biblioteca[j] = biblioteca[j + 1];
                }
                contadorLibros--;
                printf("\n[EXITO] Libro eliminado correctamente!\n");
            } else {
                printf("\n[INFO] Operacion cancelada.\n");
            }
            encontrado = 1;
            break;
        }
    }
    
    if (!encontrado) {
        printf("\n[ERROR] No se encontro un libro con ID %d.\n", idEliminar);
    }
    pausar();
}

int validarID(int id) {
    for (int i = 0; i < contadorLibros; i++) {
        if (biblioteca[i].id == id) {
            return 1;
        }
    }
    return 0;
}

void limpiarBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void pausar() {
    printf("\nPresione ENTER para continuar...");
    getchar();
}