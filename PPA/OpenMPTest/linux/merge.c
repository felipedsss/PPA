#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define THRESHOLD 1000  // Limite para a recursão paralela

void merge(int *arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int *L = (int *)malloc(n1 * sizeof(int));
    int *R = (int *)malloc(n2 * sizeof(int));

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }

    free(L);
    free(R);
}

void merge_sort_sequential(int *arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        merge_sort_sequential(arr, left, mid);
        merge_sort_sequential(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

void merge_sort_parallel(int *arr, int left, int right) {
    if (right - left < THRESHOLD) {
        merge_sort_sequential(arr, left, right);
    } else {
        int mid = left + (right - left) / 2;

        #pragma omp parallel sections
        {
            #pragma omp section
            merge_sort_parallel(arr, left, mid);

            #pragma omp section
            merge_sort_parallel(arr, mid + 1, right);
        }

        merge(arr, left, mid, right);
    }
}

int main() {
    int num_procs = omp_get_num_procs();
    printf("Número de núcleos disponíveis: %d\n", num_procs);
    omp_set_num_threads(num_procs);  // Ajusta o número de threads para o número de núcleos disponíveis

    int n = 100000000;  // 100 milhões de elementos
    int *arr_seq = (int *)malloc(n * sizeof(int));
    int *arr_par = (int *)malloc(n * sizeof(int));

    // Preenche o vetor com valores aleatórios
    for (int i = 0; i < n; i++) {
        arr_seq[i] = rand() % 1000;
        arr_par[i] = arr_seq[i];  // Copia os valores para arr_par
    }

    // Medindo o tempo de execução sequencial
    double start_time = omp_get_wtime();  // Início da contagem de tempo
    merge_sort_sequential(arr_seq, 0, n - 1);
    double end_time = omp_get_wtime();    // Fim da contagem de tempo
    printf("Tempo de execução do MergeSort Sequencial: %f segundos\n", end_time - start_time);

    // Medindo o tempo de execução paralelo com OpenMP
    start_time = omp_get_wtime();  // Início da contagem de tempo
    merge_sort_parallel(arr_par, 0, n - 1);
    end_time = omp_get_wtime();    // Fim da contagem de tempo
    printf("Tempo de execução do MergeSort Paralelo: %f segundos\n", end_time - start_time);

    // Verificando a ordenação
    int sorted = 1;
    for (int i = 1; i < n; i++) {
        if (arr_par[i - 1] > arr_par[i]) {
            sorted = 0;
            break;
        }
    }
    
    if (sorted) {
        printf("Vetor ordenado com sucesso!\n");
    } else {
        printf("Erro na ordenação!\n");
    }

    // Libera a memória
    free(arr_seq);
    free(arr_par);

    return 0;
}
