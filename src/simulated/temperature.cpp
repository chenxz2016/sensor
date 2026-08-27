#include "simulated/temperature.h"

#include <utility>

namespace platform {

SimulatedMcuTemperature::SimulatedMcuTemperature(std::vector<float> samples)
    : samples_(std::move(samples)) {}

bool SimulatedMcuTemperature::init() {
    next_sample_ = 0;
    return true;
}

std::uint32_t SimulatedMcuTemperature::read(void *raw, std::uint32_t len) {
    if (raw == nullptr || len < sizeof(float) ||
        next_sample_ >= samples_.size()) {
        return 0;
    }
    auto *value = static_cast<float *>(raw);
    *value = samples_[next_sample_++];
    return sizeof(float);
}

std::uint32_t SimulatedMcuTemperature::write(const void *, const std::uint32_t) {
    // 模拟的温度传感器，不需要写入数据
    return 0;
}


}  // namespace platform