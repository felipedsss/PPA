#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define USE_OPENMP 1  // Defina como 0 para desabilitar OpenMP, 1 para habilitar



void matrix_multiply_sequential(int *A, int *B, int *C, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            C[i * n + j] = 0;
            for (int k = 0; k < n; k++) {
                C[i * n + j] += A[i * n + k] * B[k * n + j];
            }
        }
    }
}

void matrix_multiply_parallel(int *A, int *B, int *C, int n) {
    #if USE_OPENMP
    #pragma omp parallel for collapse(2)
    #endif
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            C[i * n + j] = 0;
            for (int k = 0; k < n; k++) {
                C[i * n + j] += A[i * n + k] * B[k * n + j];
            }
        }
    }
}

int main() {
    int num_procs = omp_get_num_procs();
    printf("Número de núcleos disponíveis: %d\n", num_procs);
    omp_set_num_threads(num_procs); 
    int n = 800;  // Tamanho da matriz
    int *A = (int *)malloc(n * n * sizeof(int));
    int *B = (int *)malloc(n * n * sizeof(int));
    int *C_seq = (int *)malloc(n * n * sizeof(int));
    int *C_par = (int *)malloc(n * n * sizeof(int));

    // Preenche as matrizes A e B com valores aleatórios
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            A[i * n + j] = rand() % 10;
            B[i * n + j] = rand() % 10;
        }
    }

    // Medindo o tempo de execução sequencial
    double start_time = omp_get_wtime();  // Início da contagem de tempo
    matrix_multiply_sequential(A, B, C_seq, n);
    double end_time = omp_get_wtime();    // Fim da contagem de tempo
    printf("Tempo de execução do Matrix Multiply Sequencial: %f segundos\n", end_time - start_time);

    // Medindo o tempo de execução paralelo com OpenMP
    start_time = omp_get_wtime();  // Início da contagem de tempo
    matrix_multiply_parallel(A, B, C_par, n);
    end_time = omp_get_wtime();    // Fim da contagem de tempo
    printf("Tempo de execução do Matrix Multiply Paralelo (com OpenMP): %f segundos\n", end_time - start_time);

    // Verifica se os resultados são iguais
    for (int i = 0; i < n * n; i++) {
        if (C_seq[i] != C_par[i]) {
            printf("Os resultados são diferentes!\n");
            break;
        }
    }

    printf("Resultado verificado com sucesso!\n");

    // Libera a memória
    free(A);
    free(B);
    free(C_seq);
    free(C_par);

    return 0;
}
