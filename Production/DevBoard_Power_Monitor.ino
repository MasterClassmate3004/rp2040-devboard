#include <Wire.h>
#include <Adafruit_INA219.h>

#define SDA_PIN 20
#define SCL_PIN 21
#define SENSOR_ADDRESS 0x40
#define SHUNT_RESISTANCE 1.0

Adafruit_INA219 sensor(SENSOR_ADDRESS);
bool sensorReady = false;

void setup() {
  Serial.begin(115200);

  Wire.setSDA(SDA_PIN);
  Wire.setSCL(SCL_PIN);
  Wire.begin();
}

void loop() {
  if (!sensorReady) {
    sensorReady = sensor.begin(&Wire);

    if (!sensorReady) {
      Serial.println("INA219 not found. Check the connections.");
      delay(2000);
      return;
    }

    Serial.println("INA219 connected.");
  }

  float voltage = sensor.getBusVoltage_V();

  if (!sensor.success()) {
    Serial.println("Could not read voltage. Reconnecting...");
    sensorReady = false;
    delay(2000);
    return;
  }

  float shuntVoltage = sensor.getShuntVoltage_mV();

  if (!sensor.success()) {
    Serial.println("Could not read current. Reconnecting...");
    sensorReady = false;
    delay(2000);
    return;
  }

  float current = shuntVoltage / SHUNT_RESISTANCE;
  float power = voltage * current;

  Serial.print("Voltage: ");
  Serial.print(voltage, 3);
  Serial.print(" V | Current: ");
  Serial.print(current, 2);
  Serial.print(" mA | Power: ");
  Serial.print(power, 2);
  Serial.println(" mW");

  delay(1000);
}
