#pragma once

#include "sensor/sensor_sample.h"

#include <iostream>

namespace network {

// 网络发送
class Publisher {
public:

    // 接收传感器的更新数据
    template <typename SensorType, typename ValueType>
    void on_sensor(
        const sensor::SensorSample<SensorType, ValueType>& sample) {

        // 发送数据
        send(sample);
        std::cout << "[MQTT] publish sensor/filtered_value="
                  << sample.filtered_value << '\n';
    }

protected:

    // 通过网络发送数据
    template <typename SensorType, typename ValueType>
    void send(const sensor::SensorSample<SensorType, ValueType>& data) {
        // 请在这里完成你的网络发送
        (void)data;
    }
};

}  // namespace network