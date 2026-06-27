//COMPILAR COM gcc fft.c -o fft -lfftw3 -lfftw3_omp -lm -fopenmp
#include <stdio.h>
#include <stdlib.h>
#include <fftw3.h>
#include <omp.h>

#define VECTOR_SIZE 100000  // Tamanho do vetor (1 milhão de elementos)

int main() {
    int n = VECTOR_SIZE;
    fftw_complex *in, *out;
    fftw_plan plan_seq, plan_par;
    double start_time, end_time;

    // Alocação de memória para entrada e saída
    in = (fftw_complex*) fftw_malloc(sizeof(fftw_complex) * n);
    out = (fftw_complex*) fftw_malloc(sizeof(fftw_complex) * n);

    // Inicializando o vetor de entrada com valores aleatórios
    for (int i = 0; i < n; i++) {
        in[i][0] = rand() % 1000;  // Parte real
        in[i][1] = 0.0;            // Parte imaginária
    }

    // ---- FFT Sequencial ----
    plan_seq = fftw_plan_dft_1d(n, in, out, FFTW_FORWARD, FFTW_ESTIMATE);

    start_time = omp_get_wtime();  // Início da contagem de tempo
    fftw_execute(plan_seq);        // Execução da FFT sequencial
    end_time = omp_get_wtime();    // Fim da contagem de tempo

    printf("Tempo de execução FFT Sequencial: %f segundos\n", end_time - start_time);
    fftw_destroy_plan(plan_seq);
    // ---- FFT Paralela ----
    fftw_plan_with_nthreads(omp_get_max_threads());  // Configura o número de threads
    plan_par = fftw_plan_dft_1d(n, in, out, FFTW_FORWARD, FFTW_ESTIMATE);

    start_time = omp_get_wtime();  // Início da contagem de tempo
    fftw_execute(plan_par);        // Execução da FFT paralela
    end_time = omp_get_wtime();    // Fim da contagem de tempo

    printf("Tempo de execução FFT Paralela: %f segundos\n", end_time - start_time);

    // Limpeza
    //fftw_destroy_plan(plan_seq);
    fftw_destroy_plan(plan_par);
    fftw_cleanup();
    fftw_free(in);
    fftw_free(out);

    return 0;
}
