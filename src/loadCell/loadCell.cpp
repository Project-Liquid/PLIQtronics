#include "loadCell.h"
#include "loadCell.h"

#include <Arduino_FreeRTOS.h>

LoadCell::LoadCell(int gain, int cal) {
  this->gain = gain;
  this->cal = cal;
}

void LoadCell::begin(int DT_PIN, int SCK_PIN) {
  scale.begin(DT_PIN, SCK_PIN);
  if (!scale.wait_ready_timeout(1000)) Serial.println("Load cell not found");
  scale.tare();
}

void LoadCell::setCalFactor(float calFactor) {
  cal = calFactor;
}
void LoadCell::setGainFactor(float gainFactor) {
  gain = gainFactor;
}

void LoadCell::tare() {
  scale.tare();
}

float LoadCell::read() {
  if (scale.is_ready()) raw = scale.get_units();
  float weight_grams = raw / cal;
  float weight_lbs = weight_grams / 453.592;
  return weight_lbs;
}


void fetchAverageWeightTask(void *pvParameters) {
    FetchWeightArgs *args = (FetchWeightArgs *)pvParameters;

    fetchAverageWeight(
        args->average,
        args->lc,
        args->length
    );

    vTaskDelete(nullptr);
}

void fetchAverageWeight(float * average, LoadCell * lc, int length) {
    float sum = 0;
    for (int i = 0; i > length; i++) {
        sum += lc->read();
    }
    *average = sum/length;
}
