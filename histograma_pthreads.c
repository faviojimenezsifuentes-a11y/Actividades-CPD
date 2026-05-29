#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

int thread_count;
int data_count;
int bin_count;

double min_meas;
double max_meas;
double bin_width;

double* data;
double* bin_maxes;
int* bin_counts;

pthread_mutex_t mutex;

int Find_bin(double value) {
    int bin;

    if (value == max_meas) {
        return bin_count - 1;
    }

    bin = (int)((value - min_meas) / bin_width);

    if (bin < 0) {
        bin = 0;
    }

    if (bin >= bin_count) {
        bin = bin_count - 1;
    }

    return bin;
}

void* Thread_histogram(void* rank) {
    long my_rank = (long) rank;

    int local_data_count = data_count / thread_count;
    int my_first = my_rank * local_data_count;
    int my_last;

    if (my_rank == thread_count - 1) {
        my_last = data_count;
    } else {
        my_last = my_first + local_data_count;
    }

    int* local_bin_counts = malloc(bin_count * sizeof(int));

    for (int i = 0; i < bin_count; i++) {
        local_bin_counts[i] = 0;
    }

    for (int i = my_first; i < my_last; i++) {
        int bin = Find_bin(data[i]);
        local_bin_counts[bin]++;
    }

    pthread_mutex_lock(&mutex);

    for (int i = 0; i < bin_count; i++) {
        bin_counts[i] += local_bin_counts[i];
    }

    pthread_mutex_unlock(&mutex);

    free(local_bin_counts);

    return NULL;
}

void Print_histogram() {
    double bin_min = min_meas;

    printf("\nHistograma:\n");

    for (int i = 0; i < bin_count; i++) {
        printf("[%.2f - %.2f]: %d\n", bin_min, bin_maxes[i], bin_counts[i]);
        bin_min = bin_maxes[i];
    }
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Uso: %s <numero_de_hilos>\n", argv[0]);
        return 1;
    }

    thread_count = strtol(argv[1], NULL, 10);

    printf("Ingrese cantidad de datos: ");
    scanf("%d", &data_count);

    printf("Ingrese valor minimo: ");
    scanf("%lf", &min_meas);

    printf("Ingrese valor maximo: ");
    scanf("%lf", &max_meas);

    printf("Ingrese cantidad de bins: ");
    scanf("%d", &bin_count);

    data = malloc(data_count * sizeof(double));
    bin_maxes = malloc(bin_count * sizeof(double));
    bin_counts = malloc(bin_count * sizeof(int));

    bin_width = (max_meas - min_meas) / bin_count;

    for (int i = 0; i < bin_count; i++) {
        bin_maxes[i] = min_meas + bin_width * (i + 1);
        bin_counts[i] = 0;
    }

    printf("Ingrese los datos:\n");
    for (int i = 0; i < data_count; i++) {
        scanf("%lf", &data[i]);
    }

    pthread_t* threads = malloc(thread_count * sizeof(pthread_t));

    pthread_mutex_init(&mutex, NULL);

    for (long thread = 0; thread < thread_count; thread++) {
        pthread_create(&threads[thread], NULL, Thread_histogram, (void*) thread);
    }

    for (long thread = 0; thread < thread_count; thread++) {
        pthread_join(threads[thread], NULL);
    }

    Print_histogram();

    pthread_mutex_destroy(&mutex);

    free(data);
    free(bin_maxes);
    free(bin_counts);
    free(threads);

    return 0;
}