#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <mpi.h>   // MPI

int primo(long int n)
{
    long int i;
    for (i = 3; i <= (long int)sqrt(n); i += 2)
        if (n % i == 0)
            return 0;
    return 1;
}

int main(int argc, char *argv[])
{
    MPI_Init(&argc, &argv);  // inicializa MPI

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank); // id do processo
    MPI_Comm_size(MPI_COMM_WORLD, &size); // total de processos

    long int total_local = 0, total_global = 0;
    long int i, n = 7000000;

    // marca o tempo inicial
    double t_inicio = MPI_Wtime();

    // cada processo calcula sua fatia
    for (i = 3 + rank*2; i <= n; i += 2*size)
        if (primo(i))
            total_local++;

    // soma todos os resultados no processo mestre
    MPI_Reduce(&total_local, &total_global, 1, MPI_LONG, MPI_SUM, 0, MPI_COMM_WORLD);

    // marca o tempo final
    double t_fim = MPI_Wtime();

    if (rank == 0) {
        total_global += 1; // adiciona o 2
        printf("Processos: %d\n", size);
        printf("Quant. de primos entre 1 e n: %ld\n", total_global);
        printf("Tempo de execucao: %f segundos\n", t_fim - t_inicio);
    }

    MPI_Finalize(); // finaliza MPI
    return 0;
}
