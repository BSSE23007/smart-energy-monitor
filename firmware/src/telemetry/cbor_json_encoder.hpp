#pragma once

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace sem {

struct TelemetryFrame {
    char device_id[24] = "esp32-sem-01";
    uint32_t ts_ms = 0;
    float ch1_v = 0.0f;
    float ch1_ma = 0.0f;
    float ch2_v = 0.0f;
    float ch2_ma = 0.0f;
    bool relay1 = false;
    bool relay2 = false;
    uint8_t fault1 = 0;
    uint8_t fault2 = 0;
};

inline std::string encode_json(const TelemetryFrame& f) {
    char buf[320];
    std::snprintf(
        buf, sizeof(buf),
        "{\"device_id\":\"%s\",\"ts_ms\":%u,"
        "\"ch1\":{\"v\":%.2f,\"ma\":%.1f,\"relay\":%s,\"fault\":%u},"
        "\"ch2\":{\"v\":%.2f,\"ma\":%.1f,\"relay\":%s,\"fault\":%u}}",
        f.device_id, f.ts_ms,
        f.ch1_v, f.ch1_ma, f.relay1 ? "true" : "false", f.fault1,
        f.ch2_v, f.ch2_ma, f.relay2 ? "true" : "false", f.fault2);
    return std::string(buf);
}

// Minimal RFC 8949 CBOR encoder for integer/text/bool/float32 map payloads
class CborWriter {
public:
    void write_map_header(uint8_t count) {
        buf_.push_back(static_cast<uint8_t>(0xA0 | (count & 0x1F)));
    }

    void write_text(const char* s) {
        std::size_t len = std::strlen(s);
        if (len < 24) {
            buf_.push_back(static_cast<uint8_t>(0x60 | len));
        } else {
            buf_.push_back(0x78);
            buf_.push_back(static_cast<uint8_t>(len));
        }
        for (std::size_t i = 0; i < len; ++i) {
            buf_.push_back(static_cast<uint8_t>(s[i]));
        }
    }

    void write_uint(uint32_t v) {
        if (v < 24) {
            buf_.push_back(static_cast<uint8_t>(v));
        } else if (v <= 0xFF) {
            buf_.push_back(0x18);
            buf_.push_back(static_cast<uint8_t>(v));
        } else if (v <= 0xFFFF) {
            buf_.push_back(0x19);
            buf_.push_back(static_cast<uint8_t>((v >> 8) & 0xFF));
            buf_.push_back(static_cast<uint8_t>(v & 0xFF));
        } else {
            buf_.push_back(0x1A);
            buf_.push_back(static_cast<uint8_t>((v >> 24) & 0xFF));
            buf_.push_back(static_cast<uint8_t>((v >> 16) & 0xFF));
            buf_.push_back(static_cast<uint8_t>((v >> 8) & 0xFF));
            buf_.push_back(static_cast<uint8_t>(v & 0xFF));
        }
    }

    void write_bool(bool b) { buf_.push_back(b ? 0xF5 : 0xF4); }

    void write_float32(float val) {
        uint32_t bits = 0;
        std::memcpy(&bits, &val, sizeof(bits));
        buf_.push_back(0xFA);
        buf_.push_back(static_cast<uint8_t>((bits >> 24) & 0xFF));
        buf_.push_back(static_cast<uint8_t>((bits >> 16) & 0xFF));
        buf_.push_back(static_cast<uint8_t>((bits >> 8) & 0xFF));
        buf_.push_back(static_cast<uint8_t>(bits & 0xFF));
    }

    const std::vector<uint8_t>& bytes() const { return buf_; }

private:
    std::vector<uint8_t> buf_;
};

inline std::vector<uint8_t> encode_cbor(const TelemetryFrame& f) {
    CborWriter w;
    w.write_map_header(10);
    w.write_text("d");  w.write_text(f.device_id);
    w.write_text("ts"); w.write_uint(f.ts_ms);
    w.write_text("v1"); w.write_float32(f.ch1_v);
    w.write_text("i1"); w.write_float32(f.ch1_ma);
    w.write_text("v2"); w.write_float32(f.ch2_v);
    w.write_text("i2"); w.write_float32(f.ch2_ma);
    w.write_text("r1"); w.write_bool(f.relay1);
    w.write_text("r2"); w.write_bool(f.relay2);
    w.write_text("f1"); w.write_uint(f.fault1);
    w.write_text("f2"); w.write_uint(f.fault2);
    return w.bytes();
}

}  // namespace sem
