#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <time.h>

double Random_double(unsigned int* seed) {
    return 2.0 * rand_r(seed) / RAND_MAX - 1.0;
}

int main(int argc, char* argv[]) {
    int thread_count;
    long long int number_of_tosses;
    long long int number_in_circle = 0;

    if (argc != 2) {
        printf("Uso: %s <numero_de_hilos>\n", argv[0]);
        return 1;
    }

    thread_count = strtol(argv[1], NULL, 10);

    printf("Ingrese el numero total de lanzamientos: ");
    scanf("%lld", &number_of_tosses);

    #pragma omp parallel num_threads(thread_count) reduction(+:number_in_circle)
    {
        int my_rank = omp_get_thread_num();
        unsigned int seed = time(NULL) + my_rank * 100;

        #pragma omp for
        for (long long int toss = 0; toss < number_of_tosses; toss++) {
            double x = Random_double(&seed);
            double y = Random_double(&seed);

            double distance_squared = x * x + y * y;

            if (distance_squared <= 1.0) {
                number_in_circle++;
            }
        }
    }

    double pi_estimate = 4.0 * number_in_circle / ((double) number_of_tosses);

    printf("\nPuntos dentro del circulo: %lld\n", number_in_circle);
    printf("Total de lanzamientos: %lld\n", number_of_tosses);
    printf("Estimacion de PI: %.10f\n", pi_estimate);

    return 0;
}