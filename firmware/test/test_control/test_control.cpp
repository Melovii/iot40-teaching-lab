#include <unity.h>

#include "control.h"
#include "moving_average.h"

static LoadController make() { return LoadController(8.0f, 6.0f, 2000); }

void setUp() {}
void tearDown() {}

void test_off_at_boot() {
  LoadController c = make();
  TEST_ASSERT_FALSE(c.isOn());
}

void test_on_command_accepted_when_healthy() {
  LoadController c = make();
  TEST_ASSERT_TRUE(c.requestOn(true, 100));
  TEST_ASSERT_TRUE(c.isOn());
}

void test_on_command_refused_when_sensor_bad() {
  LoadController c = make();
  TEST_ASSERT_FALSE(c.requestOn(false, 100));
  TEST_ASSERT_FALSE(c.isOn());
}

void test_cut_at_high_limit() {
  LoadController c = make();
  c.requestOn(true, 0);
  TEST_ASSERT_TRUE(c.update(8.0f, true, 500));
  TEST_ASSERT_FALSE(c.isOn());
  TEST_ASSERT_TRUE(c.overload());
}

void test_sensor_loss_cuts_load() {
  LoadController c = make();
  c.requestOn(true, 0);
  TEST_ASSERT_TRUE(c.update(0.0f, false, 500));
  TEST_ASSERT_FALSE(c.isOn());
  TEST_ASSERT_TRUE(c.sensorFault());
}

void test_overload_clears_only_at_low_limit() {
  LoadController c = make();
  c.requestOn(true, 0);
  c.update(9.0f, true, 100);
  c.update(7.0f, true, 200);  // between the limits: still overloaded
  TEST_ASSERT_TRUE(c.overload());
  c.update(5.5f, true, 300);
  TEST_ASSERT_FALSE(c.overload());
}

void test_on_refused_while_overloaded_and_before_min_off_time() {
  LoadController c = make();
  c.requestOn(true, 0);
  c.update(9.0f, true, 1000);                 // cut at t = 1000
  TEST_ASSERT_FALSE(c.requestOn(true, 1500)); // overloaded
  c.update(5.0f, true, 1600);                 // overload clears
  TEST_ASSERT_FALSE(c.requestOn(true, 2500)); // only 1500 ms off
  TEST_ASSERT_TRUE(c.requestOn(true, 3100));  // 2100 ms off
}

void test_moving_average_fills_then_slides() {
  MovingAverage<4> a;
  a.add(4.0f);
  TEST_ASSERT_EQUAL_FLOAT(4.0f, a.value());
  a.add(8.0f);
  TEST_ASSERT_EQUAL_FLOAT(6.0f, a.value());
  a.add(0.0f);
  a.add(4.0f);
  TEST_ASSERT_TRUE(a.full());
  TEST_ASSERT_EQUAL_FLOAT(4.0f, a.value());
  a.add(12.0f);  // drops the first 4.0
  TEST_ASSERT_EQUAL_FLOAT(6.0f, a.value());
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_off_at_boot);
  RUN_TEST(test_on_command_accepted_when_healthy);
  RUN_TEST(test_on_command_refused_when_sensor_bad);
  RUN_TEST(test_cut_at_high_limit);
  RUN_TEST(test_sensor_loss_cuts_load);
  RUN_TEST(test_overload_clears_only_at_low_limit);
  RUN_TEST(test_on_refused_while_overloaded_and_before_min_off_time);
  RUN_TEST(test_moving_average_fills_then_slides);
  return UNITY_END();
}
