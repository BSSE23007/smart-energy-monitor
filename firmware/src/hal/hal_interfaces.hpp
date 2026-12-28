#pragma once

#include <cstdint>
#include <string>

namespace sem {

struct ChannelReading {
    float bus_voltage_v = 0.0f;
    float current_ma = 0.0f;
    float power_mw = 0.0f;
    bool valid = false;
};

class IClockHal {
public:
    virtual ~IClockHal() = default;
    virtual uint32_t millis() const = 0;
};

class ISensorHal {
public:
    virtual ~ISensorHal() = default;
    virtual bool init() = 0;
    virtual ChannelReading read_channel(uint8_t channel_idx) = 0;
};

class IRelayHal {
public:
    virtual ~IRelayHal() = default;
    virtual bool init() = 0;
    virtual void set_relay(uint8_t channel_idx, bool energized) = 0;
    virtual bool get_relay(uint8_t channel_idx) const = 0;
};

class IDisplayHal {
public:
    virtual ~IDisplayHal() = default;
    virtual bool init() = 0;
    virtual void render_status(
        const ChannelReading& ch1,
        const ChannelReading& ch2,
        bool relay1,
        bool relay2,
        const std::string& status_line) = 0;
};

}  // namespace sem
