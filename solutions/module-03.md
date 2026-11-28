# Module 03 solutions

Questions: [exercises/module-03.md](../exercises/module-03.md)

## Easy

1. 12-bit, 3.3 V: 3.3 / 4096 = **about 0.81 mV**. 10-bit, 5 V: 5 / 1024 = **about 4.88 mV**.
2. Random noise falls with the square root of the number of samples: sqrt(16) = **4**.

## Medium

3. Cal = 0.04096 / (Current_LSB x R_shunt) = 0.04096 / (0.0002 x 0.1) = **2048**.
4. Error budget (slide 7):

   | Source | Error |
   | ------ | ----- |
   | Divider, 1 % resistors: 0.73 x (1 % + 1 %) | 1.46 % |
   | Shunt, 1 % | 1 % |
   | Op-amp offset: 1 mV / 100 mV | 1 % |
   | Shunt drift: 50 ppm/degree x 40 degrees | 0.2 % |

   Worst case: 1.46 + 1 + 1 + 0.2 = **about 3.7 %**. Root sum of squares: sqrt(1.46 squared + 1 + 1 + 0.2 squared) = sqrt(4.17) = **about 2.0 %**. The worst case assumes every error is at its limit in the same direction. RSS is the likelier figure when the errors are independent.
5. A window of 32 samples at 100 Hz spans 320 ms, so the lag is half of it, 160 ms. Total = 10 + 160 + 100 = **270 ms**, which does **not** meet 200 ms. Fixes: keep a window of 16 (80 ms lag, 190 ms total), or shorten the decision loop.

## Hard

6. Charge per minute: awake 2 s x 100 mA = 200 mA s, asleep 58 s x 0.02 mA = 1.16 mA s. Average = 201.16 / 60 = **about 3.35 mA**. Life = 2000 mAh / 3.35 mA = **about 596 hours, about 25 days**. The 2 s awake time takes 99 % of the charge, so shortening the wake-up (or waking less often) is what helps.
7. A reference solution. It was checked with a plain C++ compiler and `assert`. It has not been built with PlatformIO or run on the board, so run `pio test -e native` yourself.

   `firmware/include/median_filter.h`:

   ```cpp
   // Median of the last N samples. Removes single-sample spikes.
   #pragma once

   template <int N>
   class MedianFilter {
   public:
     void add(float x) {
       buf_[idx_] = x;
       idx_ = (idx_ + 1) % N;
       if (count_ < N) count_++;
     }
     // Median of the samples seen so far (fewer than N right after start).
     float value() const {
       if (count_ == 0) return 0.0f;
       float tmp[N];
       for (int i = 0; i < count_; i++) tmp[i] = buf_[i];
       // Insertion sort: N is small, so this is cheap and needs no library.
       for (int i = 1; i < count_; i++) {
         float key = tmp[i];
         int j = i - 1;
         while (j >= 0 && tmp[j] > key) { tmp[j + 1] = tmp[j]; j--; }
         tmp[j + 1] = key;
       }
       return tmp[count_ / 2];
     }

   private:
     float buf_[N] = {};
     int idx_ = 0;
     int count_ = 0;
   };
   ```

   `firmware/test/test_median/test_median.cpp`, in the style of the existing tests:

   ```cpp
   #include <unity.h>

   #include "median_filter.h"

   void setUp() {}
   void tearDown() {}

   void test_empty_is_zero() {
     MedianFilter<5> m;
     TEST_ASSERT_EQUAL_FLOAT(0.0f, m.value());
   }

   void test_single_spike_removed() {
     MedianFilter<5> m;
     for (float x : {5.0f, 5.0f, 100.0f, 5.0f, 5.0f}) m.add(x);
     TEST_ASSERT_EQUAL_FLOAT(5.0f, m.value());
   }

   void test_window_slides() {
     MedianFilter<5> m;
     for (float x : {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f}) m.add(x);
     TEST_ASSERT_EQUAL_FLOAT(5.0f, m.value());  // window is 3..7
   }

   int main() {
     UNITY_BEGIN();
     RUN_TEST(test_empty_is_zero);
     RUN_TEST(test_single_spike_removed);
     RUN_TEST(test_window_slides);
     return UNITY_END();
   }
   ```

   Marking points: odd window size, a spike of one sample is removed, behaviour before the window is full, and a test for each. A median adds lag of about half the window, like the average, so a window of 3 or 5 is enough.

## Checkpoint questions

- **Resolution and accuracy:** resolution is the smallest step the ADC can show. Accuracy is how close the reading is to the true value, and it is limited by offset, gain error, drift and noise. A 12-bit ADC can have fine steps and still be wrong by several percent (the ESP32-S3 ADC is noisy and not linear).
- **Shunt value:** a larger shunt gives a bigger signal (better resolution against offset and noise) but wastes power (I squared x R) and drops voltage at the load. A smaller one has little loss but a small signal. 0.1 ohm is the compromise used here.
- **Sensor stops answering:** detect it (I2C timeout, bad or stale data), treat it as a fault, **switch the load off**, raise an alert and refuse an "on" command until the sensor is healthy again. A watchdog resets the board if the code itself hangs. The unit tests cover this (`test_sensor_loss_cuts_load`).
- **Sample fast, publish slowly:** fast sampling catches short events and feeds the protective cut and the filter, with no aliasing. Averaging also reduces noise. Publishing once a second keeps bandwidth, power and broker load low, and a person or dashboard does not need more.
