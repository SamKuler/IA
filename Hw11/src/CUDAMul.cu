#include <cuda_runtime.h>

template<typename T>
__global__ void matmul_kernel(const T* a, const T* b, T* c, int a_rows, int a_cols, int b_cols) {
    int row = blockIdx.y * blockDim.y + threadIdx.y;
    int col = blockIdx.x * blockDim.x + threadIdx.x;
    if (row < a_rows && col < b_cols) {
        T sum = 0;
        for (int k = 0; k < a_cols; ++k)
            sum += a[row * a_cols + k] * b[k * b_cols + col];
        c[row * b_cols + col] = sum;
    }
}

template<typename T>
void cuda_matmul(const T* a, const T* b, T* c, int a_rows, int a_cols, int b_cols) {
    T *d_a, *d_b, *d_c;
    size_t size_a = sizeof(T) * a_rows * a_cols;
    size_t size_b = sizeof(T) * a_cols * b_cols;
    size_t size_c = sizeof(T) * a_rows * b_cols;

    cudaMalloc(&d_a, size_a);
    cudaMalloc(&d_b, size_b);
    cudaMalloc(&d_c, size_c);

    cudaMemcpy(d_a, a, size_a, cudaMemcpyHostToDevice);
    cudaMemcpy(d_b, b, size_b, cudaMemcpyHostToDevice);

    dim3 blockDim(16, 16);
    dim3 gridDim((b_cols + 15) / 16, (a_rows + 15) / 16);
    matmul_kernel<T><<<gridDim, blockDim>>>(d_a, d_b, d_c, a_rows, a_cols, b_cols);

    cudaMemcpy(c, d_c, size_c, cudaMemcpyDeviceToHost);

    cudaFree(d_a);
    cudaFree(d_b);
    cudaFree(d_c);
}

template void cuda_matmul<float>(const float*, const float*, float*, int, int, int);
template void cuda_matmul<double>(const double*, const double*, double*, int, int, int);