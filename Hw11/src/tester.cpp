#include "matrix.h"
#include <iostream>
#include <fstream>
#include <chrono>
#include <string>
#include <string_view>
#include <algorithm>

using namespace algo;
using namespace std;

const string info=""\
"============================\n"\
"Matrix Multiplication Tester\n"\
"============================\n"\
"This program tests the performance of parallel and serial matrix multiplication.\n"\
"Requires OpenMP support for parallel execution.\n"\
"Results will be printed to the console and saved in 'results.csv'.\n"\
"Usage:\n"\
"  ./tester <matrix_size> <num_trials>\n"\
"  <matrix_size> - Size of the square matrices (e.g., 1000 for 1000x1000 matrices)\n"\
"  <num_trials> - Number of trials to run for each multiplication method\n"\
"  Example: ./tester 1000 10\n"\
"============================\n";
const string resultFileName = "results.csv";

void printUsage() {
    cout << info;
    cout << MatrixMul::ParallelInfo();
}

template<typename T>
void runTests(const Matrix<T>& a, const Matrix<T>& b, size_t numTrials) {
    ofstream resultsFile(resultFileName, ios::app);
    if (!resultsFile) {
        cerr << "Error opening results file: " << resultFileName << "\n";
        return;
    }
    #ifndef USE_CUDA
    resultsFile << "Matrix Size,Num Trials,Serial Time Average(ms),Parallel Time Average(ms)\n";
    resultsFile << "(" << a.rows << "x" << a.cols << ")x(" << b.rows << "x" << b.cols << "),"
                << numTrials << ",";
    #else
    resultsFile << "Matrix Size,Num Trials,Serial Time Average(ms),Parallel Time Average(ms),CUDA Time Average(ms)\n";
    resultsFile << "(" << a.rows << "x" << a.cols << ")x(" << b.rows << "x" << b.cols << "),"
                << numTrials << ",";
    #endif

    cout << "Matrix size: (" << a.rows << "x" << a.cols << ") x (" << b.rows << "x" << b.cols << ")\n";
    cout << "Number of trials: " << numTrials << "\n";

    int64_t serialDuration = 0;
    if(a.cols<5000)
    {
        auto start = chrono::high_resolution_clock::now();
        for (size_t i = 0; i < numTrials; ++i) {
            Matrix<T> result = MatrixMul::SerialMul(a, b);
        }
        auto end = chrono::high_resolution_clock::now();
        serialDuration = chrono::duration_cast<chrono::milliseconds>(end - start).count();
        cout << "Serial multiplication took " << serialDuration << " ms for " << numTrials << " trials.\n";
        cout << "Average time per trial: " << static_cast<double>(serialDuration) / numTrials << " ms\n";
    }
    else
    {
        cout << "Matrix size too large for serial multiplication, skipping...\n";
        serialDuration = 0;
    }

    // Save results to CSV file
    resultsFile << static_cast<double>(serialDuration) / numTrials << ",";
    resultsFile.flush();

    auto start = chrono::high_resolution_clock::now();
    for (size_t i = 0; i < numTrials; ++i) {
        Matrix<double> result = MatrixMul::ParallelMul(a, b);
    }
    auto end = chrono::high_resolution_clock::now();
    auto parallelDuration = chrono::duration_cast<chrono::milliseconds>(end - start).count();
    cout << "Parallel multiplication took " << parallelDuration << " ms for " << numTrials << " trials.\n";
    cout << "Average time per trial: " << static_cast<double>(parallelDuration) / numTrials << " ms\n";

    // Save results to CSV file
    #ifdef USE_CUDA
    resultsFile << static_cast<double>(parallelDuration) / numTrials << ",";
    #else
    resultsFile << static_cast<double>(parallelDuration) / numTrials << "\n";
    #endif
    resultsFile.flush();

    // Cuda
    #ifdef USE_CUDA
    start = chrono::high_resolution_clock::now();
    for (size_t i = 0; i < numTrials; ++i) {
        Matrix<double> result = MatrixMul::CUDAMul(a, b);
    }
    end = chrono::high_resolution_clock::now();
    auto cudaDuration = chrono::duration_cast<chrono::milliseconds>(end - start).count();
    cout << "CUDA multiplication took " << cudaDuration << " ms for " << numTrials << " trials.\n";
    cout << "Average time per trial: " << static_cast<double>(cudaDuration) / numTrials << " ms\n";
    resultsFile << static_cast<double>(cudaDuration) / numTrials << "\n";
    resultsFile.flush();
    #endif

    resultsFile.close();
}

void runTests(size_t matrixSize, size_t numTrials) {
    Matrix<double> a(matrixSize, matrixSize, 1.0); // Initialize with 1.0 for simplicity
    Matrix<double> b(matrixSize, matrixSize, 2.0);

    runTests(a, b, numTrials);
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        printUsage();
        return 1;
    }

    size_t matrixSize = stoul(argv[1]);
    size_t numTrials = stoul(argv[2]);

    if (matrixSize == 0 || numTrials == 0) {
        cerr << "Matrix size and number of trials must be greater than zero.\n";
        return 1;
    }

    cout << "Running tests for matrix size: " << matrixSize << " and number of trials: " << numTrials << "\n";
    runTests(matrixSize, numTrials);

    return 0;
}