# Module 03 exercises - Circuit and firmware

Module: [03-circuit-and-firmware](../modules/03-circuit-and-firmware/README.md). Answers for instructors and self-checking: [solutions/module-03.md](../solutions/module-03.md). Try each question first.

## Easy

1. What is the step of a 12-bit ADC with a 3.3 V reference? What about a 10-bit ADC with 5 V?
2. With 16 samples averaged, by what factor does random noise drop?

## Medium

3. Compute the INA219 calibration value for a 0.1 ohm shunt and a 200 uA current step.
4. Reproduce the error budget on slide 7: 1 % divider resistors (0.73 x 2 %), 1 % shunt, 1 mV op-amp offset on 100 mV, and 50 ppm per degree over 40 degrees. Give the worst case and the root sum of squares.
5. The filter window grows from 16 to 32 samples at 100 Hz. Recompute the local cut time: 10 ms sample, filter lag of half the window, 100 ms decision loop. Does it still meet 200 ms?

## Hard

6. A node wakes once a minute for 2 seconds at 100 mA and sleeps at 20 uA the rest of the time. What is the average current and how long does a 2000 mAh battery last?
7. Add a median filter to the firmware to remove single-sample spikes, and write a unit test for it in `firmware/test/`.

## Checkpoint questions

- Why is resolution not the same as accuracy?
- Why is the shunt value a compromise between signal and loss?
- What must the firmware do when the sensor stops answering?
- Why sample fast and publish slowly?
