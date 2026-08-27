#pragma once

#include <cstdint>

namespace sensor {

// 传感器采样数据类型
template <typename SensorType, typename ValueType = float>
struct SensorSample {
    using sensor_type = SensorType;
    using value_type = ValueType;

    ValueType raw_value{};
    ValueType filtered_value{};
    std::uint32_t sequence{};
};

}  // namespace sensor