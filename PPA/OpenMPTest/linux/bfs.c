//gcc -fopenmp -o bfs bfs.c
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_VERTICES 1000

// Definir as estruturas de dados para BFS
int graph[MAX_VERTICES][MAX_VERTICES];  // Matriz de adjacência
bool visited[MAX_VERTICES];
int queue[MAX_VERTICES];
int front = 0, rear = 0;

void bfs_sequencial(int start_vertex, int n) {
    visited[start_vertex] = true;
    queue[rear++] = start_vertex;
    printf("%d ", start_vertex);

    while (front < rear) {
        int current_vertex = queue[front++];
        for (int i = 0; i < n; i++) {
            if (graph[current_vertex][i] && !visited[i]) {
                visited[i] = true;
                queue[rear++] = i;
                printf("%d ", i);
            }
        }
    }
}

void bfs_openmp(int start_vertex, int n) {
    visited[start_vertex] = true;
    queue[rear++] = start_vertex;
    printf("%d ", start_vertex);

    #pragma omp parallel
    {
        #pragma omp for
        for (int i = 0; i < n; i++) {
            while (front < rear) {
                int current_vertex;
                #pragma omp critical
                {
                    if (front < rear) {
                        current_vertex = queue[front++];
                    }
                }

                if (front < rear) {
                    for (int j = 0; j < n; j++) {
                        if (graph[current_vertex][j] && !visited[j]) {
                            visited[j] = true;
                            #pragma omp critical
                            {
                                queue[rear++] = j;
                            }
                            printf("%d ", j);
                        }
                    }
                }
            }
        }
    }
}

int main() {
    int n = 10;  // Número de vértices no grafo
    int start_vertex = 0;

    // Inicializando o grafo (exemplo)
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            graph[i][j] = 0; // Nenhuma aresta no início
        }
    }

    // Exemplo de grafo (arestas entre os vértices)
    graph[0][1] = graph[1][0] = 1;
    graph[0][2] = graph[2][0] = 1;
    graph[1][3] = graph[3][1] = 1;
    graph[3][4] = graph[4][3] = 1;

    // Medindo tempo de execução para BFS sequencial
    clock_t start = clock();
    printf("BFS Sequencial: ");
    bfs_sequencial(start_vertex, n);
    clock_t end = clock();
    double time_taken_sequential = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("\nTempo de execução (Sequencial): %f segundos\n", time_taken_sequential);

    // Resetando as variáveis
    front = rear = 0;
    for (int i = 0; i < n; i++) {
        visited[i] = false;
    }

    // Medindo tempo de execução para BFS com OpenMP
    start = clock();
    printf("BFS com OpenMP: ");
    bfs_openmp(start_vertex, n);
    end = clock();
    double time_taken_openmp = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("\nTempo de execução (OpenMP): %f segundos\n", time_taken_openmp);

    return 0;
}
