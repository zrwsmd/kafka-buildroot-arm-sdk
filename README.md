# testkafka 说明

项目路径：

```text
E:\wulianwnag\testkafka
```

## 1. 这个目录是干嘛的

这个目录不是正式业务项目。

它的定位是：

- 用你指定的 ARM64 交叉编译器，编译 `librdkafka`
- 产出一套可给 Buildroot ARM64 系统使用的 `librdkafka` 头文件和库文件
- 再用一个最小 `producer.c` 做发送验证

你可以把它理解成：

- `librdkafka` 的 ARM64 编译与验证工作区

它主要解决两件事：

1. 证明你这套 ARM64 交叉编译器能把 `librdkafka` 编出来
2. 证明编出来的 ARM64 可执行文件放到目标机后，确实能发 Kafka 消息

## 2. 当前目录结构说明

### 2.1 `librdkafka`

路径：

```text
E:\wulianwnag\testkafka\librdkafka
```

作用：

- 从 GitHub 下载下来的 `librdkafka` 源码目录
- 用来交叉编译 ARM64 版 Kafka C 库

### 2.2 `output`

路径：

```text
E:\wulianwnag\testkafka\output
```

作用：

- `librdkafka` 交叉编译后的安装输出目录
- 这个目录才是真正给外部项目引用的目录

当前关键内容包括：

- 头文件：

```text
E:\wulianwnag\testkafka\output\include\librdkafka\rdkafka.h
```

- 静态库：

```text
E:\wulianwnag\testkafka\output\lib\librdkafka.a
```

- 共享库：

```text
E:\wulianwnag\testkafka\output\lib\librdkafka.so
```

所以如果别的项目要引用这里编好的 `librdkafka`，正确的根目录应该指向：

```text
E:\wulianwnag\testkafka\output
```

而不是上一级 `E:\wulianwnag\testkafka`

## 3. `toolchain-shim` 是什么

路径：

```text
E:\wulianwnag\testkafka\toolchain-shim
```

作用：

- 这是交叉编译时的本地辅助库目录
- 里面放的是从 ARM64 工具链 `sysroot` 里拷出来的基础系统库

当前包括：

- `libpthread.so`
- `libdl.so`
- `libm.so`
- `librt.so`

这个目录的作用不是业务运行，而是：

- 让 Windows 上的 ARM64 交叉链接过程更顺利
- 避免链接阶段找不到基础运行库

## 4. `producer.c` 和 `producer` 是什么

### 4.1 `producer.c`

路径：

```text
E:\wulianwnag\testkafka\producer.c
```

作用：

- 一个最小 Kafka Producer 测试程序
- 直接调用 `librdkafka` 的公开 API
- 用来验证交叉编译后的 ARM64 版本在目标机上是否能实际发消息

### 4.2 `producer`

路径：

```text
E:\wulianwnag\testkafka\producer
```

作用：

- `producer.c` 交叉编译后的 ARM64 可执行文件
- 上传到 Buildroot ARM64 目标机后可以直接执行

典型运行方式类似：

```sh
./producer 192.168.37.69:9092 test-topic "hello from buildroot arm64"
```

或者传你自己的 broker、topic 和消息内容。

## 5. 这个目录和正式项目的关系

当前正式项目是：

```text
E:\wulianwnag\c-kafka-trace-producer
```

这个正式项目并不直接把 `librdkafka` 源码放进去编。

它当前更接近这种关系：

1. 先在 `E:\wulianwnag\testkafka` 里把 ARM64 版 `librdkafka` 编好
2. 得到：

```text
E:\wulianwnag\testkafka\output\include
E:\wulianwnag\testkafka\output\lib\librdkafka.a
```

3. 再让 `E:\wulianwnag\c-kafka-trace-producer` 在编译时引用这套头文件和静态库

所以这个目录的定位可以理解成：

- `c-kafka-trace-producer` 的外部 `librdkafka` ARM64 依赖来源

## 6. 一句话总结

`E:\wulianwnag\testkafka` 这个目录，本质上是：

- `librdkafka` ARM64 交叉编译目录
- 最小 Producer 验证目录
- 也是后续正式项目引用 ARM64 `librdkafka` 的来源目录

最关键的交付物是：

```text
E:\wulianwnag\testkafka\output
```

尤其是：

```text
E:\wulianwnag\testkafka\output\include
E:\wulianwnag\testkafka\output\lib\librdkafka.a
```
