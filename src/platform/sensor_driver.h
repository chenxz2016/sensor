#pragma once

#include <cstdint>

namespace platform {

// 传感器驱动抽象接口
class ISensorDriver {
public:
    virtual ~ISensorDriver() = default;

    // 抽象的初始化接口，面对不同的mcu，不同的传感器类型，请从新实现这个接口
    virtual bool init() = 0;

    // 传感器读取函数
    virtual std::uint32_t read(void *raw, std::uint32_t len) = 0;
    
    // 传感器写入函数
    virtual std::uint32_t write(const void *raw, const std::uint32_t len) = 0;
};

}  // namespace platform