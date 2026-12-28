#pragma once

#include <cstdint>

namespace sem {

enum class ChannelState : uint8_t {
    IDLE_OFF = 0,
    INRUSH_GRACE = 1,
    NORMAL_ON = 2,
    FAULT_TRIPPED_HIGH = 3,
    FAULT_TRIPPED_LOW = 4
};

enum class FaultCode : uint8_t {
    NONE = 0,
    OVERCURRENT = 1,
    UNDERCURRENT_STALL = 2
};

struct FsmConfig {
    float high_trip_ma = 650.0f;
    float high_recover_ma = 550.0f;
    float low_trip_ma = 45.0f;
    float low_recover_ma = 70.0f;
    float abs_max_inrush_ma = 1200.0f;
    uint32_t inrush_grace_ms = 1500;
    uint32_t high_debounce_ms = 300;
    uint32_t low_stall_ms = 1000;
};

class RelayChannelFsm {
public:
    explicit RelayChannelFsm(const FsmConfig& cfg = FsmConfig{}) : cfg_(cfg) {}

    void command_on(uint32_t now_ms) {
        if (latched_) {
            return;  // Safety invariant: must explicitly reset latched fault first
        }
        if (state_ == ChannelState::IDLE_OFF) {
            state_ = ChannelState::INRUSH_GRACE;
            state_entered_ms_ = now_ms;
            high_fault_since_ms_ = 0;
            low_fault_since_ms_ = 0;
            relay_energized_ = true;
        }
    }

    void command_off() {
        if (!latched_) {
            state_ = ChannelState::IDLE_OFF;
            relay_energized_ = false;
            high_fault_since_ms_ = 0;
            low_fault_since_ms_ = 0;
        }
    }

    void reset_fault() {
        latched_ = false;
        fault_ = FaultCode::NONE;
        state_ = ChannelState::IDLE_OFF;
        relay_energized_ = false;
        high_fault_since_ms_ = 0;
        low_fault_since_ms_ = 0;
    }

    void step(float current_ma, bool sensor_valid, uint32_t now_ms) {
        if (state_ == ChannelState::IDLE_OFF ||
            state_ == ChannelState::FAULT_TRIPPED_HIGH ||
            state_ == ChannelState::FAULT_TRIPPED_LOW) {
            relay_energized_ = false;
            return;
        }

        if (!sensor_valid) {
            return;
        }

        if (state_ == ChannelState::INRUSH_GRACE) {
            relay_energized_ = true;
            if (current_ma > cfg_.abs_max_inrush_ma) {
                trip_high();
                return;
            }
            if ((now_ms - state_entered_ms_) >= cfg_.inrush_grace_ms) {
                state_ = ChannelState::NORMAL_ON;
                state_entered_ms_ = now_ms;
                high_fault_since_ms_ = 0;
                low_fault_since_ms_ = 0;
            }
            return;
        }

        // NORMAL_ON state with hysteresis and debounce timers
        relay_energized_ = true;

        if (current_ma > cfg_.high_trip_ma) {
            if (high_fault_since_ms_ == 0) {
                high_fault_since_ms_ = now_ms;
            } else if ((now_ms - high_fault_since_ms_) >= cfg_.high_debounce_ms) {
                trip_high();
                return;
            }
        } else if (current_ma < cfg_.high_recover_ma) {
            high_fault_since_ms_ = 0;
        }

        if (current_ma < cfg_.low_trip_ma) {
            if (low_fault_since_ms_ == 0) {
                low_fault_since_ms_ = now_ms;
            } else if ((now_ms - low_fault_since_ms_) >= cfg_.low_stall_ms) {
                trip_low();
                return;
            }
        } else if (current_ma > cfg_.low_recover_ma) {
            low_fault_since_ms_ = 0;
        }
    }

    ChannelState state() const { return state_; }
    FaultCode fault() const { return fault_; }
    bool is_relay_energized() const { return relay_energized_; }
    bool is_latched() const { return latched_; }

private:
    void trip_high() {
        state_ = ChannelState::FAULT_TRIPPED_HIGH;
        fault_ = FaultCode::OVERCURRENT;
        relay_energized_ = false;
        latched_ = true;
    }

    void trip_low() {
        state_ = ChannelState::FAULT_TRIPPED_LOW;
        fault_ = FaultCode::UNDERCURRENT_STALL;
        relay_energized_ = false;
        latched_ = true;
    }

    FsmConfig cfg_;
    ChannelState state_ = ChannelState::IDLE_OFF;
    FaultCode fault_ = FaultCode::NONE;
    bool relay_energized_ = false;
    bool latched_ = false;
    uint32_t state_entered_ms_ = 0;
    uint32_t high_fault_since_ms_ = 0;
    uint32_t low_fault_since_ms_ = 0;
};

}  // namespace sem
