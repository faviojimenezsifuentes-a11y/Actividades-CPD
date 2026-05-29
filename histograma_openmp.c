#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int Find_bin(double value, double min_meas, double max_meas, double bin_width, int bin_count) {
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

int main(int argc, char* argv[]) {
    int thread_count;
    int data_count;
    int bin_count;

    double min_meas;
    double max_meas;
    double bin_width;

    double* data;
    double* bin_maxes;
    int* bin_counts;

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

    #pragma omp parallel num_threads(thread_count)
    {
        int* local_bin_counts = malloc(bin_count * sizeof(int));

        for (int i = 0; i < bin_count; i++) {
            local_bin_counts[i] = 0;
        }

        #pragma omp for
        for (int i = 0; i < data_count; i++) {
            int bin = Find_bin(data[i], min_meas, max_meas, bin_width, bin_count);
            local_bin_counts[bin]++;
        }

        #pragma omp critical
        {
            for (int i = 0; i < bin_count; i++) {
                bin_counts[i] += local_bin_counts[i];
            }
        }

        free(local_bin_counts);
    }

    printf("\nHistograma:\n");

    double bin_min = min_meas;

    for (int i = 0; i < bin_count; i++) {
        printf("[%.2f - %.2f]: %d\n", bin_min, bin_maxes[i], bin_counts[i]);
        bin_min = bin_maxes[i];
    }

    free(data);
    free(bin_maxes);
    free(bin_counts);

    return 0;
}