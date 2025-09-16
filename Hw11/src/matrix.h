#include <omp.h>
#include <vector>
#include <string>
#include <sstream>
#include <stdexcept>

#ifdef USE_CUDA
#include <cuda_runtime.h>
template<typename T>
extern void cuda_matmul(const T*, const T*, T*, int, int, int);
#endif

namespace algo{
    template<typename T>
    class Matrix {
        public:
            using value_type = T;
            size_t rows,cols;
            std::vector<std::vector<T>> data;
            Matrix(size_t r, size_t c) : rows(r), cols(c), data(r, std::vector<T>(c)) {}
            Matrix(size_t r, size_t c, T init_value) : rows(r), cols(c), data(r, std::vector<T>(c, init_value)) {}
        
            const std::vector<T>& operator[](size_t index) const {
                return data[index];
            }
            std::vector<T>& operator[](size_t index) {
                return data[index];
            }

            const T& operator()(size_t r, size_t c) const {
                return data[r][c];
            }
            T& operator()(size_t r, size_t c) {
                return data[r][c];
            }
    };

    class MatrixMul{
        public:
            template<typename T>
            static Matrix<T> SerialMul(const Matrix<T>& a, const Matrix<T>& b) {
                if (a.cols != b.rows) {
                    throw std::invalid_argument("Matrix dimensions do not match for multiplication.");
                }
                Matrix<T> result(a.rows, b.cols);
                
                for (size_t i = 0; i < a.rows; ++i) {
                    for (size_t j = 0; j < b.cols; ++j) {
                        T sum = 0;
                        for (size_t k = 0; k < a.cols; ++k) {
                            sum += a(i, k) * b(k, j);
                        }
                        result(i, j) = sum;
                    }
                }
                return result;
            }

            template<typename T>
            static Matrix<T> ParallelMul(const Matrix<T>& a, const Matrix<T>& b) {
                if (a.cols != b.rows) {
                    throw std::invalid_argument("Matrix dimensions do not match for multiplication.");
                }
                Matrix<T> result(a.rows, b.cols);
                
                #pragma omp parallel for collapse(2)
                for (size_t i = 0; i < a.rows; ++i) {
                    for (size_t j = 0; j < b.cols; ++j) {
                        T sum = 0;
                        for (size_t k = 0; k < a.cols; ++k) {
                            sum += a(i, k) * b(k, j);
                        }
                        result(i, j) = sum;
                    }
                }
                return result;
            }

            // CUDA Mul. Just for fun :)
            template <typename T>
            static Matrix<T> CUDAMul(const Matrix<T> &a, const Matrix<T> &b)
            {
#ifndef USE_CUDA
                throw std::runtime_error("CUDA not enabled. Define USE_CUDA and link CUDA.");
#else
                if (a.cols != b.rows)
                    throw std::invalid_argument("Matrix dimensions do not match for multiplication.");

                size_t a_rows = a.rows, a_cols = a.cols, b_cols = b.cols;
                Matrix<T> result(a_rows, b_cols);

                std::vector<T> a_flat, b_flat;
                for (size_t i = 0; i < a_rows; ++i)
                    a_flat.insert(a_flat.end(), a.data[i].begin(), a.data[i].end());
                for (size_t i = 0; i < b.rows; ++i)
                    b_flat.insert(b_flat.end(), b.data[i].begin(), b.data[i].end());

                std::vector<T> c_flat(a_rows * b_cols);

                cuda_matmul<T>(a_flat.data(), b_flat.data(), c_flat.data(), a_rows, a_cols, b_cols);

                for (size_t i = 0; i < a_rows; ++i)
                    for (size_t j = 0; j < b_cols; ++j)
                        result.data[i][j] = c_flat[i * b_cols + j];

                return result;
#endif
            }

            static std::string ParallelInfo() {
                // Print OpenMP information
                std::ostringstream oss;
                oss << "OpenMP Information:\n";
                oss << "  Max Threads: " << omp_get_max_threads() << "\n";
                oss << "  Dynamic Threads: " << (omp_get_dynamic() ? "Enabled" : "Disabled") << "\n";
                oss << "  Nested Parallelism: " << (omp_get_nested() ? "Enabled" : "Disabled") << "\n";
                oss << "  Thread Limit: " << omp_get_thread_limit() << "\n";
                oss << "  Number of Threads: " << omp_get_num_threads() << "\n";
                oss << "  Number of Processors: " << omp_get_num_procs() << "\n";
                return oss.str();
            }
    };
}