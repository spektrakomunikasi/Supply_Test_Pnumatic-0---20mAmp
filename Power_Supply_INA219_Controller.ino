// Power_Supply_INA219_Controller.ino

// Library includes
#include <Wire.h>
#include <Adafruit_INA219.h>

Adafruit_INA219 ina219;

// Calibration variables
float currentCalibration = 1.0; // Adjust for calibration
int numSamples = 100; // Number of samples for averaging

// Variables for smoothing
float currentMovingAverage = 0.0;
float lowPassFilter = 0.0;
float alpha = 0.1; // Low-pass filter coefficient

void setup() {
  Serial.begin(115200);
  ina219.begin();
}

void loop() {
  float totalCurrent = 0.0;

  // Take multiple samples
  for (int i = 0; i < numSamples; i++) {
    float current = ina219.getCurrent_mA() * currentCalibration;
    totalCurrent += current;
    delay(10); // 10 ms delay between samples to stabilize readings
  }

  float averageCurrent = totalCurrent / numSamples;

  // Apply moving average and low-pass filtering
  currentMovingAverage = (currentMovingAverage * (numSamples - 1) + averageCurrent) / numSamples;
  lowPassFilter = alpha * averageCurrent + (1 - alpha) * lowPassFilter;

  // Print current readings
  Serial.print("Current (mA): ");
  Serial.println(lowPassFilter);
  delay(500); // Delay for readability
}