#include <iostream>
#include <vector>
#include <random>
#include <omp.h>   

int main() {
    
    const int N = 1000;

    std::vector<int> A(N), B(N), R(N);

    
    std::mt19937 rng(42);
    std::uniform_int_distribution<int> dist(0, 100);

    
    for (int i = 0; i < N; i++) {
        A[i] = dist(rng);
        B[i] = dist(rng);
    }

    
#pragma omp parallel for
    for (int i = 0; i < N; i++) {
        R[i] = A[i] + B[i];
    }

    
    std::cout << "Mostrando los primeros 10 elementos:\n";
    for (int i = 0; i < 10; i++) {
        std::cout << "A[" << i << "]=" << A[i]
            << "  B[" << i << "]=" << B[i]
            << "  R[" << i << "]=" << R[i] << "\n";
    }

    {

    }
    int threads = 0;
#pragma omp parallel
    {
#pragma omp single
        threads = omp_get_num_threads();
    }
    std::cout << "\nThreads usados: " << threads << "\n";

    return 0;
}
