#pragma once

#include "platform/sensor_driver.h"
#include "sensor/filter/sensor_filter.h"
#include "sensor/sensor_sample.h"

#include <functional>
#include <memory>
#include <vector>


namespace sensor::temperature {

struct TemperatureSensorTag {};

using TemperatureSample = sensor::SensorSample<TemperatureSensorTag>;

using TemperatureFilter =
    sensor::filter::ISensorFilter<TemperatureSensorTag, float>;
using TemperatureObserver = std::function<void(const TemperatureSample&)>;

// 温度传感器
class TemperatureSensor {
public:
    TemperatureSensor(platform::ISensorDriver& driver,
                      std::unique_ptr<TemperatureFilter> filter);

    // 温度传感器的初始化
    bool init();

    // 添加观察者，如果有新的温度传感器的数据，所有观察者都会观察到
    void add_observer(TemperatureObserver observer);

    // 采样实现
    bool sample();

private:
    platform::ISensorDriver& driver_;
    std::unique_ptr<TemperatureFilter> filter_;
    std::vector<TemperatureObserver> observers_;
    std::uint32_t sequence_{0};
};

}  // namespace sensor::temperature