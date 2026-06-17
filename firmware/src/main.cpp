#include <Arduino.h>

#define PRESSURE_LABEL "Pressure [V/V_in*4095]"
#define TIME_LABEL "Time [ms]"

#define PRESSURE_SENSOR_PIN GPIO_NUM_32
#define PRESSURE_READOUT_PERIOD_MS 200

#define ADC_RESOLUTION (0b1 << SOC_ADC_MAX_BITWIDTH) - 1

void printPressure(uint16_t pressure_signal){
  Serial.print(millis());
  Serial.print(",");
  Serial.print(pressure_signal);
  Serial.println();
}

void pressureSensorTaskSetup(void * parameter){
  while(true){
    uint16_t pressure_signal = analogRead(PRESSURE_SENSOR_PIN);
    printPressure(pressure_signal);
    vTaskDelay(pdMS_TO_TICKS(PRESSURE_READOUT_PERIOD_MS));
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.print(TIME_LABEL);
  Serial.print(",");
  Serial.println(PRESSURE_LABEL);
  pinMode(PRESSURE_SENSOR_PIN, INPUT);
  xTaskCreate(pressureSensorTaskSetup,
              "Pressure Reader",
              1024,
              NULL, 
              1,
              NULL);
}

void loop() {
  // put your main code here, to run repeatedly:
}
