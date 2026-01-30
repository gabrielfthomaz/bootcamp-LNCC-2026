
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>   // OpenMP

int primo(long int n)
{
    long int i;

    for (i = 3; i <= (long int)(sqrt(n)); i += 2)
        if (n % i == 0)
            return 0;

    return 1;
}

int main(int argc, char *argv[])
{
    int total = 0;
    long int i, n;
  

    double t_inicio, t_fim;  // tempo OpenMP
    int threads;


    n = 7000000;

    /* Define explicitamente o número de threads
       (pode ser sobrescrito por OMP_NUM_THREADS) */
      
    omp_set_num_threads(omp_get_max_threads());

    /* Marca tempo inicial */
    t_inicio = omp_get_wtime();

    #pragma omp parallel for reduction(+:total) schedule(dynamic)
    for (i = 3; i <= n; i += 2)
        if (primo(i))
            total++;

    /* Acrescenta o 2, que também é primo */
    total += 1;

    /* Marca tempo final */
    t_fim = omp_get_wtime();

    printf("Quant. de primos entre 1 e n: %d\n", total);
    printf("Tempo de execucao: %f segundos\n", t_fim - t_inicio);

    return 0;
}
