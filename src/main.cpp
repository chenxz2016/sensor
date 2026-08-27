#include "gui/display.h"
#include "network/publisher.h"
#include "simulated/temperature.h"
#include "sensor/filter/sensor_filter.h"
#include "sensor/temperature/temperature.h"

#include <iostream>
#include <memory>
#include <vector>

int main() {
    // 模拟的Mcu的温度传感器
    // 如果需要接入不同的mcu平台的不同温度传感器，请自己实现对应的传感器驱动
    platform::SimulatedMcuTemperature mcu({24.0F, 30.0F, 25.0F, 26.0F});

    sensor::temperature::TemperatureSensor temperature_sensor(
        mcu, std::make_unique<sensor::filter::MovingAverageFilter<
            sensor::temperature::TemperatureSensorTag>>(3));

    gui::Display display;
    network::Publisher publisher;
    if (!temperature_sensor.init()) {
        std::cerr << "Sensor driver initialization failed\n";
        return 1;
    }
    temperature_sensor.add_observer(
        [&](const auto& sample) { display.on_sensor(sample); });
    temperature_sensor.add_observer(
        [&](const auto& sample) { publisher.on_sensor(sample); });

    while (temperature_sensor.sample()) {
    }

    std::cout << "Sampling complete\n";
    return 0;
}