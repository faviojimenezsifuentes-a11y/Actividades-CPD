#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>
#include <unistd.h>

#define MAX_LINEA 1024

typedef struct Nodo {
    char* linea;
    struct Nodo* siguiente;
} Nodo;

Nodo* frente = NULL;
Nodo* final = NULL;

omp_lock_t lock_cola;

int productores_terminados = 0;
int total_productores;

void insertar_cola(char* linea) {
    Nodo* nuevo = malloc(sizeof(Nodo));
    nuevo->linea = strdup(linea);
    nuevo->siguiente = NULL;

    omp_set_lock(&lock_cola);

    if (final == NULL) {
        frente = nuevo;
        final = nuevo;
    } else {
        final->siguiente = nuevo;
        final = nuevo;
    }

    omp_unset_lock(&lock_cola);
}

char* sacar_cola() {
    char* linea = NULL;

    omp_set_lock(&lock_cola);

    if (frente != NULL) {
        Nodo* temp = frente;
        linea = temp->linea;
        frente = frente->siguiente;

        if (frente == NULL) {
            final = NULL;
        }

        free(temp);
    }

    omp_unset_lock(&lock_cola);

    return linea;
}

int cola_vacia_y_productores_terminados() {
    int resultado;

    omp_set_lock(&lock_cola);

    resultado = (frente == NULL && productores_terminados == total_productores);

    omp_unset_lock(&lock_cola);

    return resultado;
}

void marcar_productor_terminado() {
    omp_set_lock(&lock_cola);
    productores_terminados++;
    omp_unset_lock(&lock_cola);
}

void productor(int id_productor, char* nombre_archivo) {
    FILE* archivo = fopen(nombre_archivo, "r");
    char linea[MAX_LINEA];

    if (archivo == NULL) {
        printf("Productor %d: No se pudo abrir el archivo %s\n", id_productor, nombre_archivo);
        marcar_productor_terminado();
        return;
    }

    while (fgets(linea, MAX_LINEA, archivo) != NULL) {
        insertar_cola(linea);
        printf("Productor %d inserto una linea desde %s\n", id_productor, nombre_archivo);
    }

    fclose(archivo);

    marcar_productor_terminado();

    printf("Productor %d termino de leer %s\n", id_productor, nombre_archivo);
}

void consumidor(int id_consumidor) {
    while (1) {
        char* linea = sacar_cola();

        if (linea != NULL) {
            char* token;
            char* saveptr;

            token = strtok_r(linea, " \t\n", &saveptr);

            while (token != NULL) {
                printf("Consumidor %d token: %s\n", id_consumidor, token);
                token = strtok_r(NULL, " \t\n", &saveptr);
            }

            free(linea);
        } else {
            if (cola_vacia_y_productores_terminados()) {
                break;
            }

            usleep(1000);
        }
    }

    printf("Consumidor %d termino\n", id_consumidor);
}

int main(int argc, char* argv[]) {
    int productores;
    int consumidores;
    int total_hilos;

    if (argc < 4) {
        printf("Uso: %s <productores> <consumidores> <archivo1> <archivo2> ...\n", argv[0]);
        return 1;
    }

    productores = strtol(argv[1], NULL, 10);
    consumidores = strtol(argv[2], NULL, 10);

    if (argc != productores + 3) {
        printf("Error: Debe ingresar un archivo por cada productor.\n");
        printf("Ejemplo: %s 2 2 archivo1.txt archivo2.txt\n", argv[0]);
        return 1;
    }

    total_productores = productores;
    total_hilos = productores + consumidores;

    omp_init_lock(&lock_cola);

    #pragma omp parallel num_threads(total_hilos)
    {
        int id = omp_get_thread_num();

        if (id < productores) {
            productor(id, argv[id + 3]);
        } else {
            consumidor(id - productores);
        }
    }

    omp_destroy_lock(&lock_cola);

    return 0;
}