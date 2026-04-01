/*
       _          _          _ _
 _ __ (_)_  _____| | ___  __| (_)
| '_ \| \ \/ / _ \ |/ _ \/ _` | |
| |_) | |>  <  __/ |  __/ (_| | |
| .__/|_/_/\_\___|_|\___|\__,_|_|
|_|

https://links.pixeledi.eu
zigbee temperature sensor | 04.2026

*/

#ifndef ZIGBEE_MODE_ED
#error "Zigbee end device mode is not selected in Tools->Zigbee mode"
#endif

#include "SHT31.h"
#include "Wire.h"
#include "Zigbee.h"
#include <Arduino.h>

SHT31 sht;

#define TEMP_SENSOR_ENDPOINT_NUMBER 10
ZigbeeTempSensor zbTempSensor(TEMP_SENSOR_ENDPOINT_NUMBER);

static void temp_sensor_value_update(void *arg) {

  for (;;) {
    if (sht.read()) {
      zbTempSensor.setTemperature(sht.getTemperature());
    }
    delay(1000);
  }
}

void setup() {
  Serial.begin(115200);

  // xiaoc6 externe Antenne
  pinMode(WIFI_ENABLE, OUTPUT);
  digitalWrite(WIFI_ENABLE, LOW);
  delay(100);
  pinMode(WIFI_ANT_CONFIG, OUTPUT);
  digitalWrite(WIFI_ANT_CONFIG, HIGH);

  Wire.begin();
  sht.begin();

  zbTempSensor.setManufacturerAndModel("pixeledi", "pixel-thermometer");
  Zigbee.addEndpoint(&zbTempSensor);

  if (!Zigbee.begin()) {
    ESP.restart();
  }

  while (!Zigbee.connected()) {
    delay(100);
  }

  zbTempSensor.setReporting(1, 0, 1);
  xTaskCreate(temp_sensor_value_update, "temp_sensor_update", 2048, NULL, 10,
              NULL);
}

void loop() { delay(500); }
