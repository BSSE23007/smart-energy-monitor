#include "control/relay_fsm.hpp"
#include "hal/hal_interfaces.hpp"
#include "net/ring_buffer.hpp"
#include "telemetry/cbor_json_encoder.hpp"

#ifdef NATIVE_SIM
#include <iostream>
#else
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_INA219.h>
#include <Adafruit_SSD1306.h>
#endif

namespace sem {

class EnergyMonitorApp {
public:
    EnergyMonitorApp(IClockHal& clock, ISensorHal& sensors, IRelayHal& relays, IDisplayHal& display)
        : clock_(clock), sensors_(sensors), relays_(relays), display_(display) {}

    bool begin() {
        bool ok = sensors_.init() && relays_.init() && display_.init();
        uint32_t now = clock_.millis();
        fsm1_.command_on(now);
        fsm2_.command_on(now);
        return ok;
    }

    void tick(bool mqtt_connected) {
        uint32_t now = clock_.millis();
        if (now - last_sample_ms_ >= 100) {
            last_sample_ms_ = now;
            last_ch1_ = sensors_.read_channel(0);
            last_ch2_ = sensors_.read_channel(1);

            fsm1_.step(last_ch1_.current_ma, last_ch1_.valid, now);
            fsm2_.step(last_ch2_.current_ma, last_ch2_.valid, now);

            relays_.set_relay(0, fsm1_.is_relay_energized());
            relays_.set_relay(1, fsm2_.is_relay_energized());
        }

        if (now - last_oled_ms_ >= 500) {
            last_oled_ms_ = now;
            display_.render_status(
                last_ch1_, last_ch2_,
                fsm1_.is_relay_energized(), fsm2_.is_relay_energized(),
                mqtt_connected ? "MQTT:TLS" : "MQTT:BUF");
        }

        if (now - last_pub_ms_ >= 1000) {
            last_pub_ms_ = now;
            TelemetryFrame frame{};
            frame.ts_ms = now;
            frame.ch1_v = last_ch1_.bus_voltage_v;
            frame.ch1_ma = last_ch1_.current_ma;
            frame.ch2_v = last_ch2_.bus_voltage_v;
            frame.ch2_ma = last_ch2_.current_ma;
            frame.relay1 = fsm1_.is_relay_energized();
            frame.relay2 = fsm2_.is_relay_energized();
            frame.fault1 = static_cast<uint8_t>(fsm1_.fault());
            frame.fault2 = static_cast<uint8_t>(fsm2_.fault());
            if (!mqtt_connected) {
                offline_buf_.push(frame);
            }
        }
    }

    const RelayChannelFsm& fsm1() const { return fsm1_; }
    const RelayChannelFsm& fsm2() const { return fsm2_; }
    std::size_t buffered_count() const { return offline_buf_.size(); }

private:
    IClockHal& clock_;
    ISensorHal& sensors_;
    IRelayHal& relays_;
    IDisplayHal& display_;

    RelayChannelFsm fsm1_;
    RelayChannelFsm fsm2_;
    RingBuffer<TelemetryFrame, 128> offline_buf_;
    ChannelReading last_ch1_{};
    ChannelReading last_ch2_{};
    uint32_t last_sample_ms_ = 0;
    uint32_t last_oled_ms_ = 0;
    uint32_t last_pub_ms_ = 0;
};

}  // namespace sem

#ifndef UNIT_TEST
#ifdef NATIVE_SIM
int main() {
    std::cout << "[native] Smart Energy Monitor HAL/FSM target compiled cleanly.\n";
    return 0;
}
#else
// Hardware ESP32 entry point (requires physical INA219 0x40/0x41 + SSD1306 0x3C)
class EspClockHal : public sem::IClockHal {
public:
    uint32_t millis() const override { return ::millis(); }
};
class EspSensorHal : public sem::ISensorHal {
    Adafruit_INA219 ina1_{0x40};
    Adafruit_INA219 ina2_{0x41};
public:
    bool init() override {
        Wire.begin();
        return ina1_.begin() && ina2_.begin();
    }
    sem::ChannelReading read_channel(uint8_t ch) override {
        Adafruit_INA219& dev = (ch == 0) ? ina1_ : ina2_;
        sem::ChannelReading r;
        r.bus_voltage_v = dev.getBusVoltage_V();
        r.current_ma = dev.getCurrent_mA();
        r.power_mw = dev.getPower_mW();
        r.valid = true;
        return r;
    }
};
class EspRelayHal : public sem::IRelayHal {
    static constexpr uint8_t PINS[2] = {26, 27};
    bool state_[2] = {false, false};
public:
    bool init() override {
        pinMode(PINS[0], OUTPUT);
        pinMode(PINS[1], OUTPUT);
        set_relay(0, false);
        set_relay(1, false);
        return true;
    }
    void set_relay(uint8_t ch, bool en) override {
        if (ch < 2) {
            state_[ch] = en;
            digitalWrite(PINS[ch], en ? HIGH : LOW);
        }
    }
    bool get_relay(uint8_t ch) const override { return ch < 2 ? state_[ch] : false; }
};
class EspDisplayHal : public sem::IDisplayHal {
    Adafruit_SSD1306 oled_{128, 64, &Wire, -1};
public:
    bool init() override { return oled_.begin(SSD1306_SWITCHCAPVCC, 0x3C); }
    void render_status(const sem::ChannelReading& c1, const sem::ChannelReading& c2,
                       bool r1, bool r2, const std::string& st) override {
        oled_.clearDisplay();
        oled_.setTextSize(1);
        oled_.setTextColor(SSD1306_WHITE);
        oled_.setCursor(0, 0);
        oled_.printf("SEM %s\n", st.c_str());
        oled_.printf("C1:%.1fV %.0fmA %s\n", c1.bus_voltage_v, c1.current_ma, r1 ? "ON" : "OFF");
        oled_.printf("C2:%.1fV %.0fmA %s\n", c2.bus_voltage_v, c2.current_ma, r2 ? "ON" : "OFF");
        oled_.display();
    }
};

static EspClockHal g_clock;
static EspSensorHal g_sensors;
static EspRelayHal g_relays;
static EspDisplayHal g_display;
static sem::EnergyMonitorApp g_app(g_clock, g_sensors, g_relays, g_display);

void setup() {
    Serial.begin(115200);
    g_app.begin();
}
void loop() {
    g_app.tick(false);
}
#endif
#endif
