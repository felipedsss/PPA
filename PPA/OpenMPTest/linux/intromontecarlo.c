#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

int main() {
    long long num_points = 1000000; // Número total de pontos (quanto maior, mais preciso)
    long long inside_circle = 0;    // Contador de pontos dentro do círculo
    double x, y;                   // Coordenadas x e y
    double pi_estimate;            // Estimativa de pi

    // Inicializa o gerador de números aleatórios
    srand(time(NULL));

    // Monte Carlo: gera pontos aleatórios e verifica se estão dentro do círculo
    for (long long i = 0; i < num_points; i++) {
        x = (double)rand() / RAND_MAX; // Gera x entre 0 e 1
        y = (double)rand() / RAND_MAX; // Gera y entre 0 e 1

        if (x * x + y * y <= 1) {
            inside_circle++;
        }
    }

    // Estimação de pi: razão entre pontos no círculo e total
    pi_estimate = 4.0 * (double)inside_circle / (double)num_points;

    // Exibe o resultado
    printf("Pontos totais: %lld\n", num_points);
    printf("Pontos dentro do círculo: %lld\n", inside_circle);
    printf("Estimativa de pi: %.10f\n", pi_estimate);

    return 0;
}
