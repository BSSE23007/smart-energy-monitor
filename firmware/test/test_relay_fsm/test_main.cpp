#include <unity.h>
#include "control/relay_fsm.hpp"
#include "net/ring_buffer.hpp"
#include "telemetry/cbor_json_encoder.hpp"

using namespace sem;

void setUp(void) {}
void tearDown(void) {}

void test_inrush_grace_suppresses_transient(void) {
    RelayChannelFsm fsm;
    fsm.command_on(0);
    TEST_ASSERT_EQUAL(ChannelState::INRUSH_GRACE, fsm.state());
    TEST_ASSERT_TRUE(fsm.is_relay_energized());

    // 800 mA inrush spike during 1500 ms grace (< 1200 mA abs max) should NOT trip
    fsm.step(800.0f, true, 500);
    TEST_ASSERT_EQUAL(ChannelState::INRUSH_GRACE, fsm.state());
    TEST_ASSERT_TRUE(fsm.is_relay_energized());

    // After grace window expires, transitions to NORMAL_ON
    fsm.step(210.0f, true, 1600);
    TEST_ASSERT_EQUAL(ChannelState::NORMAL_ON, fsm.state());
    TEST_ASSERT_TRUE(fsm.is_relay_energized());
}

void test_high_load_trip_latch_and_reset(void) {
    RelayChannelFsm fsm;
    fsm.command_on(0);
    fsm.step(200.0f, true, 1600);  // Enter NORMAL_ON

    // Overcurrent > 650 mA for >= 300 ms
    fsm.step(720.0f, true, 2000);
    TEST_ASSERT_EQUAL(ChannelState::NORMAL_ON, fsm.state());
    fsm.step(720.0f, true, 2350);
    TEST_ASSERT_EQUAL(ChannelState::FAULT_TRIPPED_HIGH, fsm.state());
    TEST_ASSERT_EQUAL(FaultCode::OVERCURRENT, fsm.fault());
    TEST_ASSERT_FALSE(fsm.is_relay_energized());
    TEST_ASSERT_TRUE(fsm.is_latched());

    // Latch blocks command_on until explicit reset
    fsm.command_on(2500);
    TEST_ASSERT_FALSE(fsm.is_relay_energized());

    fsm.reset_fault();
    TEST_ASSERT_FALSE(fsm.is_latched());
    TEST_ASSERT_EQUAL(ChannelState::IDLE_OFF, fsm.state());

    fsm.command_on(2600);
    TEST_ASSERT_TRUE(fsm.is_relay_energized());
}

void test_low_load_stall_trip(void) {
    RelayChannelFsm fsm;
    fsm.command_on(0);
    fsm.step(210.0f, true, 1600);  // NORMAL_ON

    // Stall current < 45 mA for >= 1000 ms
    fsm.step(12.0f, true, 2000);
    TEST_ASSERT_TRUE(fsm.is_relay_energized());
    fsm.step(10.0f, true, 3050);
    TEST_ASSERT_EQUAL(ChannelState::FAULT_TRIPPED_LOW, fsm.state());
    TEST_ASSERT_EQUAL(FaultCode::UNDERCURRENT_STALL, fsm.fault());
    TEST_ASSERT_FALSE(fsm.is_relay_energized());
    TEST_ASSERT_TRUE(fsm.is_latched());
}

void test_cbor_smaller_than_json_and_ring_buffer(void) {
    TelemetryFrame f{};
    f.ts_ms = 42000;
    f.ch1_v = 12.05f;
    f.ch1_ma = 215.4f;
    f.ch2_v = 11.98f;
    f.ch2_ma = 198.2f;
    f.relay1 = true;
    f.relay2 = true;

    std::string j = encode_json(f);
    std::vector<uint8_t> c = encode_cbor(f);
    TEST_ASSERT_TRUE(c.size() < j.size());
    TEST_ASSERT_EQUAL_UINT8(0xAA, c[0]);  // CBOR 10-item map

    RingBuffer<uint32_t, 3> rb;
    TEST_ASSERT_TRUE(rb.push(1));
    TEST_ASSERT_TRUE(rb.push(2));
    TEST_ASSERT_TRUE(rb.push(3));
    TEST_ASSERT_FALSE(rb.push(4));  // overwrites oldest (1)
    uint32_t out = 0;
    TEST_ASSERT_TRUE(rb.pop(out));
    TEST_ASSERT_EQUAL_UINT32(2, out);
}

int main(int argc, char** argv) {
    UNITY_BEGIN();
    RUN_TEST(test_inrush_grace_suppresses_transient);
    RUN_TEST(test_high_load_trip_latch_and_reset);
    RUN_TEST(test_low_load_stall_trip);
    RUN_TEST(test_cbor_smaller_than_json_and_ring_buffer);
    return UNITY_END();
}
