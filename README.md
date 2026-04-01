# ESP32-C6 Zigbee Temperatur-Sensor (SHT31)

Dieses Projekt macht aus einem ESP32-C6 einen Zigbee-End-Device-Temperatursensor.

## Was hier passiert

- Der ESP32-C6 startet als Zigbee End Device.
- Ein SHT31 wird per I2C ausgelesen.
- Die gemessene Temperatur wird jede Sekunde aktualisiert.
- Der Sensor meldet die Werte als Zigbee Temperature Sensor an dein Zigbee-Netz.
- Nach dem Pairing kann die Temperatur z. B. in Home Assistant genutzt werden.

## Video

Mein Video: https://youtu.be/BghjrjYVG8Y
