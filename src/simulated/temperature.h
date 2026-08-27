#pragma once

#include "platform/sensor_driver.h"

#include <cstddef>
#include <vector>

namespace platform {

// 模拟的传感器驱动，可以运行host主机上的模拟温度传感器
class SimulatedMcuTemperature final : public ISensorDriver {
public:
    explicit SimulatedMcuTemperature(std::vector<float> samples);

    // 初始化
    bool init() ;

    // 读取数据
    std::uint32_t read(void *raw, std::uint32_t len) override;

    // 写入数据
    std::uint32_t write(const void *raw, const std::uint32_t len) override;

private:
    std::vector<float> samples_;
    std::size_t next_sample_{0};
};

}  // namespace platform