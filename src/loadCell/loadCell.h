#ifndef LOADCELL_H
#define LOADCELL_H

#include <Arduino.h>
#include <HX711.h>

class LoadCell {
private:
  HX711 scale;
  float cal = 0;
  int gain;
  float raw = 0;

public:
  LoadCell(int gain = 128, int cal = 0);
  void begin(int DT_PIN, int SCK_PIN);
  float getAverage(int samples = 100);
  void setCalFactor(float calFactor);
  void setGainFactor(float gainFactor);
  void tare();
  float read();
};

struct FetchWeightArgs {
    float *average;
    LoadCell *lc;
    int length;
    uint32_t timeout;
};

// call like this:
// FetchWeightArgs args = {
//     &averageWeight,
//     &loadCell,
//     10,
//     1000
// };

// xTaskCreate(
//     fetchAverageWeightTask,
//     "Fetch Weight",
//     256,
//     &args,
//     2,
//     nullptr
// );

void fetchAverageWeightTask(void *pvParameters);

void fetchAverageWeight(float * average, LoadCell * lc, int length);
#endif
