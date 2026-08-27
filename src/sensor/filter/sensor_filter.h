#pragma once

#include "sensor/sensor_sample.h"

#include <cstddef>
#include <deque>
#include <stdexcept>

namespace sensor::filter {

template <typename SensorType, typename ValueType = float>
using SensorSample = sensor::SensorSample<SensorType, ValueType>;

// 抽象滤波算法
template <typename SensorType, typename ValueType = float>
class ISensorFilter {
public:
    using sample_type = SensorSample<SensorType, ValueType>;

    virtual ~ISensorFilter() = default;
    virtual void reset() = 0;
    virtual void apply(sample_type& sample) = 0;
};

// 不操作原始数据，直接通过
template <typename SensorType, typename ValueType = float>
class NoOpFilter final : public ISensorFilter<SensorType, ValueType> {
public:
    using sample_type = typename ISensorFilter<SensorType, ValueType>::sample_type;

    void reset() override {}
    void apply(sample_type& sample) override {
        sample.filtered_value = sample.raw_value;
    }
};

// 滑动平均滤波算法
template <typename SensorType, typename ValueType = float>
class MovingAverageFilter final : public ISensorFilter<SensorType, ValueType> {
public:
    using sample_type = typename ISensorFilter<SensorType, ValueType>::sample_type;

    explicit MovingAverageFilter(std::size_t window_size) : window_size_(window_size) {
        if (window_size_ == 0) {
            throw std::invalid_argument("moving average window must be positive");
        }
    }

    void reset() override {
        values_.clear();
        sum_ = ValueType{};
    }

    void apply(sample_type& sample) override {
        values_.push_back(sample.raw_value);
        sum_ += sample.raw_value;
        if (values_.size() > window_size_) {
            sum_ -= values_.front();
            values_.pop_front();
        }
        sample.filtered_value = sum_ / static_cast<ValueType>(values_.size());
    }

private:
    std::size_t window_size_;
    std::deque<ValueType> values_;
    ValueType sum_{};
};

// 指数滤波器算法
template <typename SensorType, typename ValueType = float>
class ExponentialFilter final : public ISensorFilter<SensorType, ValueType> {
public:
    using sample_type = typename ISensorFilter<SensorType, ValueType>::sample_type;

    explicit ExponentialFilter(ValueType alpha) : alpha_(alpha) {
        if (alpha_ <= ValueType{} || alpha_ > ValueType{1}) {
            throw std::invalid_argument("exponential filter alpha must be in (0, 1]");
        }
    }

    void reset() override {
        filtered_ = ValueType{};
        initialized_ = false;
    }

    void apply(sample_type& sample) override {
        if (!initialized_) {
            filtered_ = sample.raw_value;
            initialized_ = true;
        } else {
            filtered_ = alpha_ * sample.raw_value +
                        (ValueType{1} - alpha_) * filtered_;
        }
        sample.filtered_value = filtered_;
    }

private:
    ValueType alpha_;
    ValueType filtered_{};
    bool initialized_{false};
};

/*

还可以添加一下滤波算法：
1. 限幅滤波
2. 中值滤波
3. 算术平均
4. 中位值平均
5. 一阶惯性滤波
6. 卡尔曼滤波

*/

}  // namespace sensor::filter