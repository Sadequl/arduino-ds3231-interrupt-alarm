# Arduino DS3231 Interrupt Alarm

Use a DS3231 real-time clock to trigger an Arduino hardware interrupt at a future date and time.

This is a focused RTC project: no radio, occupancy sensor, or deep-sleep code is included.

## What this project demonstrates

- DS3231 RTC initialization
- Alarm 1 configuration
- Using the DS3231 INT/SQW output
- Arduino external interrupts
- Clearing and disabling an RTC alarm after it fires

## Hardware

- Arduino Uno, Nano, or ATmega328P Pro Mini
- DS3231 RTC module

## Wiring

| DS3231 | Arduino Uno / Pro Mini |
|---|---|
| VCC | Appropriate module supply |
| GND | GND |
| SDA | A4 |
| SCL | A5 |
| INT/SQW | D3 |

The sketch uses `INPUT_PULLUP` on D3.

## Library

Install **RTClib by Adafruit**.

## Alarm interval

By default, the example sets an alarm **30 seconds in the future**:

```cpp
const uint32_t alarmDelaySeconds = 30;
```

Change this value as needed.

## Important alarm-mode detail

The example uses:

```cpp
DS3231_A1_Date
```

so Alarm 1 matches the date, hour, minute, and second.

Using `DS3231_A1_Second` would only match the seconds field, which is not equivalent to scheduling a complete future timestamp.

## Run

1. Upload the sketch.
2. Open Serial Monitor at 115200 baud.
3. The RTC time is set to compile time if the RTC reports lost power.
4. A future alarm is configured.
5. D3 receives a falling-edge interrupt when the alarm fires.

## License

MIT License.
