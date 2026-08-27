# Cross-MCU Temperature Sensor Framework

这是一个以温度传感器为例的 C++17 分层示例。`TemperatureSensor` 不依赖具体 MCU、GUI 或网络库，业务模块通过订阅采样事件获得数据。

## 分层

- `src/platform`：MCU 驱动接入层。实现 `ISensorDriver::init()` 和 `ISensorDriver::read()` 即可接入 ADC、I2C、SPI 或 RTOS 驱动。
- `src/sensor/temperature`：温度传感器领域层，负责采样编排、序号与事件分发。
- `src/sensor/filter`：通用传感器滤波算法，基于 `SensorSample<SensorType, ValueType>` 工作。
- `src/sensor/sensor_sample.h`：通用采样数据模板，通过传感器标签类型区分不同传感器。
- `src/gui`：GUI 订阅者示例。
- `src/network`：MQTT/网络发布订阅者示例。
- `src/main.cpp`：组合根，只负责装配依赖与启动采样。

## 切换滤波器

传入任意 `ISensorFilter<SensorType, ValueType>` 实现即可切换策略：

```cpp
using TemperatureFilter = sensor::filter::MovingAverageFilter<TemperatureSensorTag>;
TemperatureSensor sensor(mcu, std::make_unique<TemperatureFilter>(5));
// 或：sensor::filter::ExponentialFilter<TemperatureSensorTag>(0.2F)
```

内置 `NoOpFilter`、`MovingAverageFilter` 和 `ExponentialFilter`，可继续增加中值滤波、限幅滤波等策略而不修改采集和业务层。滤波器接收完整采样对象，并写入其 `filtered_value`。

## 复用采样类型

不同传感器可以使用自己的标签类型实例化同一模板：

```cpp
struct PressureSensorTag {};
using PressureSample = sensor::SensorSample<PressureSensorTag, double>;
```

公共字段为 `raw_value`、`filtered_value` 和 `sequence`；单位与含义由具体传感器层定义。

GUI 与网络接口同样是通用模板接口，不依赖温度类型：

```cpp
display.on_temperature(pressure_sample);
publisher.on_temperature(pressure_sample);
```

## 构建宿主机示例

```bash
cmake -S . -B build-host -DCMAKE_CXX_COMPILER=/usr/bin/g++
cmake --build build-host
./build-host/temperature_demo
```

真实 MCU 工程只需将 `SimulatedMcuTemperature` 替换为目标平台驱动，并由目标平台自己的构建系统提供启动文件、时钟和硬件初始化。