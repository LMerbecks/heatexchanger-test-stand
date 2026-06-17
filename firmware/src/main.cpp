#include <Arduino.h>
#include <OneWire.h>
#include <DallasTemperature.h>

#define PRESSURE_LABEL "Pressure [V/V_in*4095]"
#define TEMPERATURE_LABEL_1 "Temperature1 [°C]"
#define TEMPERATURE_LABEL_2 "Temperature2 [°C]"
#define TIME_LABEL "Time [ms]"

#define PRESSURE_SENSOR_PIN GPIO_NUM_32
#define ONEWIRE_PIN GPIO_NUM_33
#define SENSOR_READOUT_PERIODS_MS 2000

#define ADC_RESOLUTION (0b1 << SOC_ADC_MAX_BITWIDTH) - 1

OneWire temperature_bus(ONEWIRE_PIN);

DallasTemperature temperature_sensors(&temperature_bus);

DeviceAddress upstreamTemperatureSensor = {0x28, 0x52, 0x22, 0xDE, 0x00, 0xC4};
DeviceAddress downstreamTemperatureSensor = {0x28, 0x2b, 0xff, 0x2c, 0xe0, 0x0f};

void searchTempSensors(){
  uint8_t address[8];
  while(temperature_bus.search(address)){
    if(temperature_bus.crc8(address,7) != address[7]){
      Serial.print("0x");
      for(int i = 0; i<8;i++){
        Serial.print(address[i],HEX);
      }
      Serial.println("Address corrupted!");
      continue;
    }
    Serial.print("New address: 0x");
    for(int i = 0; i<8;i++){
      Serial.print(address[i],HEX);
    }
    Serial.println();
  }
}

void printAddress(DeviceAddress deviceAddress)
{
  for (uint8_t i = 0; i < 8; i++)
  {
    // zero pad the address if necessary
    if (deviceAddress[i] < 16) Serial.print("0");
    Serial.print(deviceAddress[i], HEX);
  }
}


void printSensorData(float upstream_temperature, float downstream_temperature, uint16_t pressure_signal) {
  Serial.print(millis());
  Serial.print(",");
  Serial.print(upstream_temperature);
  Serial.print(",");
  Serial.print(downstream_temperature);
  Serial.print(",");
  Serial.print(pressure_signal);
  Serial.println();
}

void sensorTaskSetup(void * parameter){
  uint16_t pressure_signal;
  float upstream_temperature;
  float downstream_temperature;
  temperature_sensors.getAddress(upstreamTemperatureSensor, 0);
  temperature_sensors.getAddress(downstreamTemperatureSensor, 1);
  printAddress(upstreamTemperatureSensor);
  Serial.println();
  printAddress(downstreamTemperatureSensor);
  Serial.println();

  Serial.print(TIME_LABEL);
  Serial.print(",");
  Serial.print(TEMPERATURE_LABEL_1);
  Serial.print(",");
  Serial.print(TEMPERATURE_LABEL_2);
  Serial.print(",");
  Serial.print(PRESSURE_LABEL);
  Serial.println();
  while(true){
    temperature_sensors.requestTemperatures();
    upstream_temperature = temperature_sensors.getTempC(upstreamTemperatureSensor);
    downstream_temperature = temperature_sensors.getTempC(downstreamTemperatureSensor);
    pressure_signal = analogRead(PRESSURE_SENSOR_PIN);
    printSensorData(upstream_temperature, downstream_temperature, pressure_signal);
    vTaskDelay(1);
  }
}

void setup() {
  Serial.begin(115200);
  temperature_sensors.begin();
  delay(1000);
  searchTempSensors();
  delay(1000);
  pinMode(PRESSURE_SENSOR_PIN, INPUT);
  xTaskCreate(sensorTaskSetup,
              "Pressure Reader",
              1024,
              NULL, 
              1,
              NULL);
}

void loop() {
  // put your main code here, to run repeatedly:
}
