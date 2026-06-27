//COMPILAR COM gcc -fopenmp -o lu_decomposition lu_decomposition.c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <omp.h>

#define N 200 // Tamanho da matriz

// Função para preencher a matriz com valores aleatórios entre -10 e 10
void fillMatrixWithRandomValues(float matrix[N][N], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            matrix[i][j] = (rand() % 21) - 10; // Gera números entre -10 e 10
        }
    }
}

// Função para a decomposição LU sem OpenMP
void luDecompositionWithoutOpenMP(float matrix[N][N], float L[N][N], float U[N][N], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = i; j < n; j++) {
            U[i][j] = matrix[i][j];
            for (int k = 0; k < i; k++) {
                U[i][j] -= L[i][k] * U[k][j];
            }
        }

        for (int j = i; j < n; j++) {
            if (i == j)
                L[i][i] = 1;
            else {
                L[j][i] = matrix[j][i];
                for (int k = 0; k < i; k++) {
                    L[j][i] -= L[j][k] * U[k][i];
                }
                L[j][i] /= U[i][i];
            }
        }
    }
}

// Função para a decomposição LU com OpenMP (ajustada)
void luDecompositionWithOpenMP(float matrix[N][N], float L[N][N], float U[N][N], int n) {
    // Ajuste o número de threads para o sistema
    omp_set_num_threads(4);  // Teste com 4 threads ou o número de núcleos disponíveis no seu sistema

    for (int i = 0; i < n; i++) {
        // Paralelizar a atualização de U[i][j] para j >= i
        #pragma omp parallel for
        for (int j = i; j < n; j++) {
            U[i][j] = matrix[i][j];
            for (int k = 0; k < i; k++) {
                U[i][j] -= L[i][k] * U[k][j];
            }
        }

        // Paralelizar a atualização de L[j][i] para j > i
        #pragma omp parallel for
        for (int j = i + 1; j < n; j++) { // Começar de j = i + 1
            L[j][i] = matrix[j][i];
            for (int k = 0; k < i; k++) {
                L[j][i] -= L[j][k] * U[k][i];
            }
            L[j][i] /= U[i][i];
        }

        // A diagonal de L é sempre 1, então não precisa de paralelização
        L[i][i] = 1;
    }
}

int main() {
    float matrix[N][N];

    // Inicializa a semente para números aleatórios
    srand(time(NULL));

    // Preenche a matriz com valores aleatórios
    fillMatrixWithRandomValues(matrix, N);

    float L_withoutOpenMP[N][N] = {0}, U_withoutOpenMP[N][N] = {0};
    float L_withOpenMP[N][N] = {0}, U_withOpenMP[N][N] = {0};

    clock_t start_time, end_time;

    // Decomposição LU sem OpenMP
    start_time = clock();
    luDecompositionWithoutOpenMP(matrix, L_withoutOpenMP, U_withoutOpenMP, N);
    end_time = clock();
    double time_withoutOpenMP = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    // Decomposição LU com OpenMP
    start_time = clock();
    luDecompositionWithOpenMP(matrix, L_withOpenMP, U_withOpenMP, N);
    end_time = clock();
    double time_withOpenMP = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    // Resultados e comparação
    printf("Decomposição LU sem OpenMP:\n");
    printf("Tempo de execução: %f segundos\n", time_withoutOpenMP);

    printf("\nDecomposição LU com OpenMP:\n");
    printf("Tempo de execução: %f segundos\n", time_withOpenMP);

    return 0;
}
