# Module 04 exercises - End-to-end IoT

Module: [04-end-to-end-iot](../modules/04-end-to-end-iot/README.md). Answers for instructors and self-checking: [solutions/module-04.md](../solutions/module-04.md). Try each question first.

## Easy

1. A reading is 5.2 when the recent mean is 5.0 and the spread is 0.1. What is the z-score?
2. Write the topic for the power reading of a second node.

## Medium

3. For bell-curve noise, 0.27 % of normal readings fall beyond 3 standard deviations. How many false alarms per hour at one reading per second? At one every 10 seconds?
4. A test has 20 faults, 17 caught, and 5 false alarms in 10 hours. Compute recall, precision and false alarms per hour.
5. Why is the model fitted on normal data only, and why is it tested on runs it did not see?

## Hard

6. Raise the z-score threshold from 3 to 4. Predict, then check with the code in `models/`, what happens to missed faults and false alarms.
7. Write a Python script that subscribes to `energy/node1/power` with `paho-mqtt` and runs the z-score on live readings.

## Checkpoint questions

- Why does the protective cut run on the board and not in the model?
- What does a retained message do, and what does last will do?
- Why do you store the timestamp and the sequence number?
