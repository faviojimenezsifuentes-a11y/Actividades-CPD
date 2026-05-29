#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>

void* Funcion_vacia(void* args) {
    return NULL;
}

double Obtener_tiempo() {
    struct timeval tiempo;
    gettimeofday(&tiempo, NULL);
    return tiempo.tv_sec + tiempo.tv_usec / 1000000.0;
}

int main(int argc, char* argv[]) {
    int thread_count;
    int repeticiones;
    double inicio, fin, tiempo_total, tiempo_promedio;

    if (argc != 3) {
        printf("Uso: %s <numero_de_hilos> <repeticiones>\n", argv[0]);
        return 1;
    }

    thread_count = strtol(argv[1], NULL, 10);
    repeticiones = strtol(argv[2], NULL, 10);

    pthread_t* threads = malloc(thread_count * sizeof(pthread_t));

    if (threads == NULL) {
        printf("Error al reservar memoria.\n");
        return 1;
    }

    inicio = Obtener_tiempo();

    for (int r = 0; r < repeticiones; r++) {
        for (long t = 0; t < thread_count; t++) {
            pthread_create(&threads[t], NULL, Funcion_vacia, NULL);
        }

        for (int t = 0; t < thread_count; t++) {
            pthread_join(threads[t], NULL);
        }
    }

    fin = Obtener_tiempo();

    tiempo_total = fin - inicio;
    tiempo_promedio = tiempo_total / (thread_count * repeticiones);

    printf("\nNumero de hilos: %d\n", thread_count);
    printf("Repeticiones: %d\n", repeticiones);
    printf("Tiempo total: %.10f segundos\n", tiempo_total);
    printf("Tiempo promedio por thread: %.10f segundos\n", tiempo_promedio);

    free(threads);

    return 0;
}