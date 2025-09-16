### 部分排序算法分析
##### by Zeng Guanyang
src为源文件目录，bin为生成文件目录  
本作业在Windows系统下完成。若使用Makefile，需要make，g++，python3环境。 
由于使用到了concept,C++版本不低于C++20,
Python版本推荐为3.12.9，需要安装matplotlib,numpy,pandas,scipy库。

Makefile编译方法：
```shell
make all
```
会在`bin`目录下生成`tester`，`analyzer.py`三个文件

运行方法：
```shell
make run -- $ARGS
```
其中`$ARGS`为`tester`的参数，详细使用可以通过`make run -- -h`或者`./bin/tester -h`查看
其中截取内容如下：
```shell
Usage: tester [options]
Options:
  -h, --help                       : Print this message
  -t, --times TIMES                : Number of times to test each sort function
  -c, --check                      : Enable checking if the array is sorted after sorting
  -d, --distinct                   : Generate distinct random array
  -o, --output FILENAME            : Output file name
  -n NUM1 NUM2 ...                 : Test for array sizes NUM1, NUM2, ...
  --enable-all                     : Test all available sort functions
  --disable-all                    : Test no sort functions
  --enable-sort SORT1 SORT2 ...    : Enable sort functions SORT1, SORT2, ...
  --disable-sort SORT1 SORT2 ...   : Disable sort functions SORT1, SORT2, ...
  --sorts                          : Print all available sort function names
```
默认的数据生成文件名称为`sort_test_result.csv`。由于此次在tester中没有附加popen调用`analyzer.py`，所以需要手动调用`analyzer.py`进行分析。

清理方法：
```shell
make clean
```
这会删除bin目录。

### 详细说明
程序分为了几个部分:
1. `src/sorter.h`中实现了排序算法，包括了`InsertionSort`，`MergeSort`，`QuickSort`，`RadixSort`，`ShellSort`,`TimSort`。并且利用泛型编程实现各类排序算法，通过`concept`进行约束。
2. `src/tester.cpp`中实现了对排序算法的测试，支持不同的测试参数。利用多线程生成测试参数。为了避免磁盘IO耗时，测试数据不再保存到文件。
3. `src/analyzer.py`中实现了对测试数据的分析，可指定要分析的文件。用于绘图和拟合。具体绘图内容需要根据实际情况进行修改。
4. `src/ProgressBar.h`中实现了一个进度条，用于显示测试进度。