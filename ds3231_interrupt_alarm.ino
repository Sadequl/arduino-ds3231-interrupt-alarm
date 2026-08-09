/*
  Arduino DS3231 Interrupt Alarm
  ------------------------------
  Sets DS3231 Alarm 1 for a complete future date/time and
  handles the INT/SQW output using an Arduino interrupt.

  Author: Mohammad Sadequl Islam
  License: MIT
*/

#include <Wire.h>
#include <RTClib.h>

RTC_DS3231 rtc;

const uint8_t rtcInterruptPin = 3;
const uint32_t alarmDelaySeconds = 30;

volatile bool alarmTriggered = false;

void setup() {
  Serial.begin(115200);
  pinMode(rtcInterruptPin, INPUT_PULLUP);

  if (!rtc.begin()) {
    Serial.println("Could not find DS3231.");
    while (true) {}
  }

  if (rtc.lostPower()) {
    Serial.println("RTC lost power; setting time to sketch compile time.");
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }

  rtc.disable32K();
  rtc.writeSqwPinMode(DS3231_OFF);

  rtc.clearAlarm(1);
  rtc.clearAlarm(2);
  rtc.disableAlarm(2);

  scheduleAlarm();

  attachInterrupt(
    digitalPinToInterrupt(rtcInterruptPin),
    onRtcAlarm,
    FALLING
  );
}

void loop() {
  if (alarmTriggered) {
    noInterrupts();
    alarmTriggered = false;
    interrupts();

    rtc.clearAlarm(1);
    rtc.disableAlarm(1);

    DateTime now = rtc.now();

    Serial.print("Alarm triggered at ");
    printDateTime(now);
    Serial.println();
  }
}

void scheduleAlarm() {
  DateTime now = rtc.now();
  DateTime alarmTime = now + TimeSpan(alarmDelaySeconds);

  bool success = rtc.setAlarm1(alarmTime, DS3231_A1_Date);

  Serial.print("Alarm scheduled for ");
  printDateTime(alarmTime);
  Serial.println();

  if (!success) {
    Serial.println("Failed to configure Alarm 1.");
  }
}

void onRtcAlarm() {
  alarmTriggered = true;
}

void printDateTime(const DateTime &dt) {
  Serial.print(dt.year());
  Serial.print('-');
  printTwoDigits(dt.month());
  Serial.print('-');
  printTwoDigits(dt.day());
  Serial.print(' ');
  printTwoDigits(dt.hour());
  Serial.print(':');
  printTwoDigits(dt.minute());
  Serial.print(':');
  printTwoDigits(dt.second());
}

void printTwoDigits(uint8_t value) {
  if (value < 10) {
    Serial.print('0');
  }
  Serial.print(value);
}
