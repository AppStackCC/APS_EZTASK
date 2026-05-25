// Native unit tests for APS_EZTASK. Run with: pio test -e native
#include <Arduino.h>  // host mock with mockSetMillis / mockAdvanceMillis
#include <unity.h>

#include "aps_eztask.h"

static int countA = 0;
static int countB = 0;
static void taskA() { countA++; }
static void taskB() { countB++; }

void setUp() {
  mockSetMillis(0);
  countA = 0;
  countB = 0;
}
void tearDown() {}

void test_capacity_and_add() {
  APS_EZTASK s(2);
  TEST_ASSERT_EQUAL_UINT8(2, s.capacity());
  TEST_ASSERT_EQUAL_UINT8(0, s.count());
  TEST_ASSERT_EQUAL_INT(0, s.add(taskA, 100));
  TEST_ASSERT_EQUAL_INT(1, s.add(taskB, 100));
  TEST_ASSERT_EQUAL_UINT8(2, s.count());
  // full -> INVALID_INDEX
  TEST_ASSERT_EQUAL_INT(APS_EZTASK::INVALID_INDEX, s.add(taskA, 100));
  // null fn -> INVALID_INDEX
  TEST_ASSERT_EQUAL_INT(APS_EZTASK::INVALID_INDEX, s.add(nullptr, 100));
}

void test_zero_capacity_is_safe() {
  APS_EZTASK s(0);
  TEST_ASSERT_EQUAL_UINT8(0, s.capacity());
  TEST_ASSERT_EQUAL_INT(APS_EZTASK::INVALID_INDEX, s.add(taskA, 100));
  s.start();
  s.run();  // must not crash
  TEST_ASSERT_TRUE(true);
}

void test_runs_at_interval() {
  APS_EZTASK s(1);
  s.add(taskA, 100);
  s.start();
  // not due yet
  mockSetMillis(50);
  s.run();
  TEST_ASSERT_EQUAL_INT(0, countA);
  // due at +100
  mockSetMillis(100);
  s.run();
  TEST_ASSERT_EQUAL_INT(1, countA);
  // next period
  mockSetMillis(199);
  s.run();
  TEST_ASSERT_EQUAL_INT(1, countA);
  mockSetMillis(200);
  s.run();
  TEST_ASSERT_EQUAL_INT(2, countA);
}

void test_stopped_does_not_run() {
  APS_EZTASK s(1);
  s.add(taskA, 10);
  // not started
  mockSetMillis(1000);
  s.run();
  TEST_ASSERT_EQUAL_INT(0, countA);
  TEST_ASSERT_FALSE(s.is_running());
  s.start();
  TEST_ASSERT_TRUE(s.is_running());
  s.run();
  TEST_ASSERT_EQUAL_INT(1, countA);
}

void test_enable_disable() {
  APS_EZTASK s(1);
  int idx = s.add(taskA, 100, false);  // start disabled
  s.start();
  mockSetMillis(1000);
  s.run();
  TEST_ASSERT_EQUAL_INT(0, countA);  // disabled -> no run
  // enable restarts the interval from now (1000)
  TEST_ASSERT_TRUE(s.set_enable(idx, true));
  mockSetMillis(1099);
  s.run();
  TEST_ASSERT_EQUAL_INT(0, countA);  // 99ms < 100ms
  mockSetMillis(1100);
  s.run();
  TEST_ASSERT_EQUAL_INT(1, countA);
  TEST_ASSERT_TRUE(s.get_enable(idx));
}

void test_first_run_is_interval_after_add() {
  APS_EZTASK s(1);
  mockSetMillis(5000);
  s.add(taskA, 100);  // added at t=5000
  s.start();
  mockSetMillis(5050);
  s.run();
  TEST_ASSERT_EQUAL_INT(0, countA);  // must NOT fire immediately
  mockSetMillis(5100);
  s.run();
  TEST_ASSERT_EQUAL_INT(1, countA);
}

void test_interval_uint32_not_truncated() {
  APS_EZTASK s(1);
  uint32_t big = 60000;  // 1 minute — would overflow a 16-bit int on AVR
  int idx = s.add(taskA, big);
  TEST_ASSERT_EQUAL_UINT32(big, s.get_interval(idx));
  TEST_ASSERT_TRUE(s.set_interval(idx, 300000u));  // 5 min
  TEST_ASSERT_EQUAL_UINT32(300000u, s.get_interval(idx));
  // out of range
  TEST_ASSERT_FALSE(s.set_interval(9, 1));
  TEST_ASSERT_EQUAL_UINT32(0, s.get_interval(9));
}

void test_millis_overflow_wrap() {
  APS_EZTASK s(1);
  mockSetMillis(0xFFFFFFF0u);  // near the 49.7-day wrap
  s.add(taskA, 100);
  s.start();
  mockSetMillis(0xFFFFFFF0u + 50);
  s.run();
  TEST_ASSERT_EQUAL_INT(0, countA);
  mockSetMillis(0xFFFFFFF0u + 100);  // wraps past 0
  s.run();
  TEST_ASSERT_EQUAL_INT(1, countA);  // unsigned subtraction stays correct
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_capacity_and_add);
  RUN_TEST(test_zero_capacity_is_safe);
  RUN_TEST(test_runs_at_interval);
  RUN_TEST(test_stopped_does_not_run);
  RUN_TEST(test_enable_disable);
  RUN_TEST(test_first_run_is_interval_after_add);
  RUN_TEST(test_interval_uint32_not_truncated);
  RUN_TEST(test_millis_overflow_wrap);
  return UNITY_END();
}
