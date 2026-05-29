#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

int thread_count;
long long int number_of_tosses;
long long int number_in_circle = 0;

pthread_mutex_t mutex;

double Random_double(unsigned int* seed) {
    return 2.0 * rand_r(seed) / RAND_MAX - 1.0;
}

void* Monte_carlo_pi(void* rank) {
    long my_rank = (long) rank;

    long long int local_tosses = number_of_tosses / thread_count;
    long long int local_number_in_circle = 0;

    unsigned int seed = time(NULL) + my_rank * 100;

    for (long long int toss = 0; toss < local_tosses; toss++) {
        double x = Random_double(&seed);
        double y = Random_double(&seed);

        double distance_squared = x * x + y * y;

        if (distance_squared <= 1.0) {
            local_number_in_circle++;
        }
    }

    pthread_mutex_lock(&mutex);
    number_in_circle += local_number_in_circle;
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Uso: %s <numero_de_hilos>\n", argv[0]);
        return 1;
    }

    thread_count = strtol(argv[1], NULL, 10);

    printf("Ingrese el numero total de lanzamientos: ");
    scanf("%lld", &number_of_tosses);

    pthread_t* threads = malloc(thread_count * sizeof(pthread_t));

    pthread_mutex_init(&mutex, NULL);

    for (long thread = 0; thread < thread_count; thread++) {
        pthread_create(&threads[thread], NULL, Monte_carlo_pi, (void*) thread);
    }

    for (long thread = 0; thread < thread_count; thread++) {
        pthread_join(threads[thread], NULL);
    }

    double pi_estimate = 4.0 * number_in_circle / ((double) number_of_tosses);

    printf("\nPuntos dentro del circulo: %lld\n", number_in_circle);
    printf("Total de lanzamientos: %lld\n", number_of_tosses);
    printf("Estimacion de PI: %.10f\n", pi_estimate);

    pthread_mutex_destroy(&mutex);
    free(threads);

    return 0;
}