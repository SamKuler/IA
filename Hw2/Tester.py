import pandas as pd
import matplotlib.pyplot as plt
from functools import wraps
import time
import decimal

results = []


def TimeRecord(func):
    @wraps(func)
    def wrapper(*args, **kwargs):
        if not hasattr(wrapper, 'is_outer_call'):
            wrapper.is_outer_call = True
        if wrapper.is_outer_call:
            wrapper.is_outer_call = False
            start = time.perf_counter_ns()
            result = func(*args, **kwargs)
            end = time.perf_counter_ns()
            global results
            results.append({
                'Function': func.__name__,
                'n': args[0],
                'Time(ms)': (end-start)/1e6
                # 'Result': result
            })
            wrapper.is_outer_call = True
            return result
        else:
            return func(*args, **kwargs)
    return wrapper


@TimeRecord
def fib_recursive(n):
    if n <= 1:
        return n
    else:
        return fib_recursive(n-1) + fib_recursive(n-2)


@TimeRecord
def fib_iterative(n):
    if n <= 1:
        return n
    a, b = 0, 1
    for i in range(2, n+1):
        a, b = b, a+b
    return b


@TimeRecord
def fib_matrix(n):
    if n <= 1:
        return n

    def matrix_mul(A, B):
        nrows, ncols = len(A), len(B[0])
        result = [[0] * ncols for _ in range(nrows)]
        for i in range(nrows):
            for j in range(ncols):
                for k in range(len(B)):
                    result[i][j] += A[i][k] * B[k][j]
        return result
    a = [[1, 1], [1, 0]]
    ans = [[1, 0], [0, 1]]
    n = n-1
    while n:
        if n % 2:
            ans = matrix_mul(ans, a)
        a = matrix_mul(a, a)
        n //= 2
    return ans[0][0]


@TimeRecord
def fib_int_formula(n):
    if n <= 1:
        return n
    n = n-1
    return (4 << n*(3+n)) // ((4 << 2*n) - (2 << n) - 1) & ((2 << n) - 1)


@TimeRecord
def fib_formula(n):
    if n <= 1:
        return n
    decimal.getcontext().prec = 100
    sqrt5 = decimal.Decimal(5).sqrt()
    phi = decimal.Decimal((1 + sqrt5) / 2)
    phi_ = decimal.Decimal((1 - sqrt5) / 2)
    return int((phi**n - phi_**n) / sqrt5)


def Test():
    checker = True
    test_points = [_ for _ in range(1, 1000)] + \
        [_ for _ in range(1000, 200001, 100)]
    for i in test_points:
        print(f"Calulating for n = {i}")
        if i <= 35:
            print(f"Recursive Calulating...")
            fib_recursive(i)
        print(f"Iterative Calulating...")
        res = fib_iterative(i)
        if checker:
            print(f"Formula Calulating...")
            res2 = fib_formula(i)
            if res != res2:
                checker = False
        print(f"Matrix Calulating...")
        fib_matrix(i)
        if i <= 12500:
            print(f"Integer Formula Calulating...")
            fib_int_formula(i)
        print("-"*50)

    global results
    df = pd.DataFrame(results)
    df.to_csv('results.csv', index=False)


def Plot():
    df = pd.read_csv('results.csv')
    plt.figure(figsize=(12, 8), dpi=350)
    plt.rcParams.update({'font.family': 'times new roman'})

    for func in df['Function'].unique():
        df_func = df[df['Function'] == func]
        plt.plot(df_func['n'], df_func['Time(ms)'], label=func)

    # testn = [_ for _ in range(1, 10000)]
    # testt = [0.0000000028*n*n*n for n in testn]
    # plt.plot(testn, testt, label='O(n^3)', linestyle='--')

    plt.title('Fibonacci Time Complexity')
    plt.xlabel('n')
    plt.xlim(0, 200000)
    plt.ylabel('Time(ms)')
    plt.ylim(0, 300)
    plt.legend()
    plt.show()


if __name__ == "__main__":
    Test()
    Plot()
