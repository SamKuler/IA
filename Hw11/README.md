# 矩阵串行/并行算法比较
##### by Zeng Guanyang

---
使用到了CUDA，因此建议装有CUDA。如果没有，在Makefile中去除`-DUSE_CUDA`即可。

使用Makefile编译方法：
```shell
make all
```
会在`bin`目录下生成`tester`，`analyzer.py`两个文件

运行方法：
```sh
make run -- $ARGS
```
其中`$ARGS`为`tester`的参数，详细使用可以通过`make run`查看帮助信息。
其中截取部分内容如下：
```sh
Usage:
  ./tester <matrix_size> <num_trials>
  <matrix_size> - Size of the square matrices (e.g., 1000 for 1000x1000 matrices)
  <num_trials> - Number of trials to run for each multiplication method
  Example: ./tester 1000 10
```
第一个为测试的矩阵乘法（方阵）的大小，第二个为测试的次数。可以多次测量取平均。

清理方法：
```sh
make clean
```
注意，这会删除bin目录。

运行`analyzer.py`方法：
```shell
make anal
```
这会根据`results.csv`中的数据生成相关图表。

启动Debug：
```shell
make debug
```

---

程序分为了几个部分:
- `tester.cpp` 为测试程序，可以指定测试的相关参数，结果会保存到`result.csv`（默认）中。
- `analyzer.py` 为分析程序，读取`result.csv`中的数据并进行图表绘制。
- `matrix.h`提供了矩阵类的定义和串行、OpenMP并行的乘法实现以及CUDA的乘法接口。
- `CUDAMul.cu`提供了CUDA并行的乘法实现。
- `run.sh`提供了一个简单的脚本用来快速运行测试，参数为测试次数。