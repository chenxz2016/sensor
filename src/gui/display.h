#pragma once

#include "sensor/sensor_sample.h"

#include <iostream>

namespace gui {

// gui
class Display {
public:

    // 接收传感器的更新数据
    template <typename SensorType, typename ValueType>
    void on_sensor(
        const sensor::SensorSample<SensorType, ValueType>& sample) {
        
        // 更新gui的内容
        update(sample);
        std::cout << "[GUI] filtered_value=" << sample.filtered_value << '\n';
    }

protected:
    template <typename SensorType, typename ValueType>
    void update(const sensor::SensorSample<SensorType, ValueType>& data) {
        // 请在这里更新你的GUI图像内容
        (void)data;
    }
};

}  // namespace gui