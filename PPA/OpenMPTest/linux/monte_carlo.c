//COMPILAR COM gcc monte_carlo.c -o monte_carlo -fopenmp -lm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#ifdef _OPENMP
#include <omp.h>
#endif

// Função Monte Carlo sem OpenMP
double monte_carlo_serial(long long num_points) {
    long long inside_circle = 0;
    double x, y;

    for (long long i = 0; i < num_points; i++) {
        x = (double)rand() / RAND_MAX;
        y = (double)rand() / RAND_MAX;

        if (x * x + y * y <= 1) {
            inside_circle++;
        }
    }

    return 4.0 * (double)inside_circle / (double)num_points;
}

// Função Monte Carlo com OpenMP
double monte_carlo_parallel(long long num_points) {
    long long inside_circle = 0;

#ifdef _OPENMP
    #pragma omp parallel
    {
        long long local_inside_circle = 0;
        unsigned int seed = omp_get_thread_num(); // Semente única para cada thread
        double x, y;

        #pragma omp for
        for (long long i = 0; i < num_points; i++) {
            x = (double)rand_r(&seed) / RAND_MAX; // Usando rand_r para evitar conflitos entre threads
            y = (double)rand_r(&seed) / RAND_MAX;

            if (x * x + y * y <= 1) {
                local_inside_circle++;
            }
        }

        #pragma omp atomic
        inside_circle += local_inside_circle;
    }
#else
    printf("OpenMP não está habilitado!\n");
#endif

    return 4.0 * (double)inside_circle / (double)num_points;
}

int main() {
    long long num_points = 10000000; // Número total de pontos
    double start_time, end_time;
    double pi_serial, pi_parallel;

    srand(time(NULL)); // Inicializa o gerador de números aleatórios

    // Execução serial
    start_time = (double)clock() / CLOCKS_PER_SEC;
    pi_serial = monte_carlo_serial(num_points);
    end_time = (double)clock() / CLOCKS_PER_SEC;
    printf("Resultado Serial:\n");
    printf("Estimativa de pi: %.10f\n", pi_serial);
    printf("Tempo de execução (Serial): %.5f segundos\n", end_time - start_time);

    // Execução paralela (com OpenMP)
#ifdef _OPENMP
    start_time = omp_get_wtime();
    pi_parallel = monte_carlo_parallel(num_points);
    end_time = omp_get_wtime();
    printf("\nResultado Paralelo (com OpenMP):\n");
    printf("Estimativa de pi: %.10f\n", pi_parallel);
    printf("Tempo de execução (Paralelo): %.5f segundos\n", end_time - start_time);
#else
    printf("\nOpenMP não está habilitado. Não foi possível executar a versão paralela.\n");
#endif

    return 0;
}
