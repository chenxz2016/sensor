#include "sensor/temperature/temperature.h"

#include <stdexcept>

namespace sensor::temperature {

TemperatureSensor::TemperatureSensor(
    platform::ISensorDriver& driver,
    std::unique_ptr<TemperatureFilter> filter)
    : driver_(driver), filter_(std::move(filter)) {
    if (!filter_) {
        throw std::invalid_argument("temperature filter must not be null");
    }
}

bool TemperatureSensor::init() {
    // 驱动初始化
    return driver_.init();
}

void TemperatureSensor::add_observer(TemperatureObserver observer) {
    // 添加观察者
    if (observer) {
        observers_.push_back(std::move(observer));
    }
}

bool TemperatureSensor::sample() {
    // 采样
    float raw_value = 0.0F;
    if (driver_.read(&raw_value, sizeof(raw_value)) != sizeof(raw_value)) {
        return false;
    }

    TemperatureSample sample{raw_value, 0.0F, sequence_++};
    filter_->apply(sample);
    for (const auto& observer : observers_) {
        observer(sample);
    }
    return true;
}

}  // namespace sensor::temperature