### 平面最近点对分析
##### by Zeng Guanyang
src为源文件目录，bin为生成文件目录  
本作业在Linux系统下完成。需要make，g++，python3环境。 
C++版本不低于C++17，Python版本推荐为3.12.9

编译方法：
```shell
make all
```
会在`bin`目录下生成`generator.py`，`tester`，`analyzer.py`三个文件

运行方法：
```shell
make run -- $ARGS
```
其中`$ARGS`为`tester`的参数，详细使用可以通过`make run -- -h`或者`./bin/tester -h`查看

清理方法：
```shell
make clean
```

### 详细说明
程序分为了几个部分
- 生成点集`generator.py`，生成的点集保存在`data`目录下，有多个生成参数可以指定，包括数据规模，点范围，是否绘制点集等，详细使用可以通过`./bin/generator.py -h`查看
- 测试程序`tester.cpp`，测试程序的详细使用可以通过`make run -- -h`或者`./bin/tester -h`查看，支持指定输入输出文件，以及自动化测试（通过popen调用`generator.py`生成数据，随后测试，最后调用`analyzer.py`分析结果）。生成数据以及测试均为多线程执行。
- 分析程序`analyzer.py`，需指定要分析的csv文件。绘制并且保存时间图像，包括每个算法单独的时间图像，以及所有算法在前$10k$个点上的时间图像。并且对每个算法各自的理论复杂度进行拟合，在控制台输出。
- Makefile，提供了编译，运行，清理的方法

注：生成的测试数据保存在程序实际执行路径下的`data`目录下，绘图结果统一保存在`plots`目录下，测试结果保存在实际执行路径下，默认为`result.csv`