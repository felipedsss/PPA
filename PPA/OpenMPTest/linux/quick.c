#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define VECTOR_SIZE 5000
#define THRESHOLD ((VECTOR_SIZE < 40000) ? 1000 : (VECTOR_SIZE / 1000))
 // Limite para a recursão paralela

// Função para trocar dois elementos
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Função para particionar o vetor
int partition(int *arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

// Quicksort sequencial
void quicksort_sequential(int *arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quicksort_sequential(arr, low, pi - 1);
        quicksort_sequential(arr, pi + 1, high);
    }
}

// Quicksort paralelo
void quicksort_parallel(int *arr, int low, int high) {
    if (high - low < THRESHOLD) {
        quicksort_sequential(arr, low, high);
    } else {
        if (low < high) {
            int pi = partition(arr, low, high);

            #pragma omp parallel sections
            {
                #pragma omp section
                quicksort_parallel(arr, low, pi - 1);

                #pragma omp section
                quicksort_parallel(arr, pi + 1, high);
            }
        }
    }
}

int main() {
    int num_procs = omp_get_num_procs();
    printf("Número de núcleos disponíveis: %d\n", num_procs);
    omp_set_num_threads(num_procs);  // Ajusta o número de threads para o número de núcleos disponíveis

    int n = VECTOR_SIZE;  // 1 milhão de elementos
    int *arr_seq = (int *)malloc(n * sizeof(int));
    int *arr_par = (int *)malloc(n * sizeof(int));

    // Preenche o vetor com valores aleatórios
    for (int i = 0; i < n; i++) {
        arr_seq[i] = rand() % 1000;
        arr_par[i] = arr_seq[i];  // Copia os valores para arr_par
    }

    // Medindo o tempo de execução sequencial
    double start_time = omp_get_wtime();  // Início da contagem de tempo
    quicksort_sequential(arr_seq, 0, n - 1);
    double end_time = omp_get_wtime();    // Fim da contagem de tempo
    printf("Tempo de execução do Quicksort Sequencial: %f segundos\n", end_time - start_time);
    
    // Verificando a ordenação para a versão sequencial
    int sorted = 1;
    for (int i = 1; i < n; i++) {
        if (arr_seq[i - 1] > arr_seq[i]) {
            sorted = 0;
            break;
        }
    }
    
    if (sorted) {
        printf("Vetor ordenado com sucesso (sequencial)!\n");
    } else {
        printf("Erro na ordenação (sequencial)!\n");
    }

    // Medindo o tempo de execução paralelo com OpenMP
    start_time = omp_get_wtime();  // Início da contagem de tempo
    quicksort_parallel(arr_par, 0, n - 1);
    end_time = omp_get_wtime();    // Fim da contagem de tempo
    printf("Tempo de execução do Quicksort Paralelo: %f segundos\n", end_time - start_time);

    // Verificando a ordenação para a versão paralela
    sorted = 1;
    for (int i = 1; i < n; i++) {
        if (arr_par[i - 1] > arr_par[i]) {
            sorted = 0;
            break;
        }
    }
    
    if (sorted) {
        printf("Vetor ordenado com sucesso (paralelo)!\n");
    } else {
        printf("Erro na ordenação (paralelo)!\n");
    }

    // Libera a memória
    free(arr_seq);
    free(arr_par);

    return 0;
}
