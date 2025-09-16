### 字符串匹配算法比较
##### by Zeng Guanyang
---
本作业在Ubuntu 24.04LTS系统下完成。
src为源文件目录，bin为生成文件目录。
使用Makefile构建项目。
Python相关依赖在`requirements.txt`中，可以使用`pip install -r requirements.txt`安装。

使用Makefile编译方法：
```shell
make all
```
会在`bin`目录下生成`tester`，`analyzer.py`两个文件

运行方法：
```shell
make run -- $ARGS
```
其中`$ARGS`为`tester`的参数，详细使用可以通过`make run -- -h`或者`./bin/tester -h`查看
其中截取内容如下：
```shell
Usage:
     --random  --text-len N --pat-len M [--alphabet alpha|digit|special|alnum|all|custom:<str>]
     --worst
     --file <file> --pattern <pattern>
     [--csv <csvfile>]
```
random为随机生成字符串，text-len为文本长度，pat-len为模式长度，alphabet为字符集，默认为`all`。
worst为最坏情况，为固定测试。
file为文件输入，pattern为模式。
csv为结果输出文件名，默认为`result.csv`。
在根目录下，提供了一个`example.txt`文件，用于文件测试。


清理方法：
```shell
make clean
```
这会删除bin目录。

运行`analyzer.py`方法：
```shell
make anal
```

启动Debug：
```shell
make debug
```

---

程序分为了几个部分:
- `tester.cpp` 为测试程序，可以指定测试的相关参数，结果会保存到`result.csv`（默认）中
- `analyzer.py` 为分析程序，读取`result.txt`中的数据并进行图表绘制，需要在程序中指定要绘制的数据。支持两类数据绘制，一个是固定的模式长度，变化文本长度，另一个是固定的文本长度，变化模式长度。
- `matcher.cpp`/`matcher.hpp` 为字符串匹配算法的实现