#include <Arduino.h>
#include <stdarg.h>
#include <string.h>

#include "edge_impulse_project.h"
#include "project_config.h"

namespace {

float g_features[2] = {0.0f, 0.0f};

int raw_feature_get_data(size_t offset, size_t length, float *out_ptr) {
  memcpy(out_ptr, g_features + offset, length * sizeof(float));
  return 0;
}

}  // namespace

void ei_printf(const char *format, ...) {
  static char print_buffer[512];

  va_list args;
  va_start(args, format);
  const int written = vsnprintf(print_buffer, sizeof(print_buffer), format, args);
  va_end(args);

  if (written > 0) {
    Serial.write(print_buffer);
  }
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(10);

  pinMode(kExternalLedPin, OUTPUT);
  pinMode(kBuiltinLedPin, OUTPUT);
  digitalWrite(kExternalLedPin, LOW);
  digitalWrite(kBuiltinLedPin, LOW);

  delay(1000);
  ei_printf("\nEdge Impulse TinyML course project ready.\n");
  ei_printf("Expected DSP frame size: %lu\n", static_cast<unsigned long>(EI_CLASSIFIER_DSP_INPUT_FRAME_SIZE));
  ei_printf("Positive label: %s, threshold: %.2f\n", kPositiveLabel, kPositiveThreshold);
}

void loop() {
  if (EI_CLASSIFIER_DSP_INPUT_FRAME_SIZE != 2) {
    ei_printf("This project expects a 2-feature model, but the imported Edge Impulse model expects %lu features.\n",
              static_cast<unsigned long>(EI_CLASSIFIER_DSP_INPUT_FRAME_SIZE));
    delay(2000);
    return;
  }

  g_features[0] = static_cast<float>(analogRead(kSensor1Pin));
  g_features[1] = static_cast<float>(analogRead(kSensor2Pin));

  signal_t signal;
  signal.total_length = EI_CLASSIFIER_DSP_INPUT_FRAME_SIZE;
  signal.get_data = &raw_feature_get_data;

  ei_impulse_result_t result = {0};
  EI_IMPULSE_ERROR res = run_classifier(&signal, &result, false);
  if (res != EI_IMPULSE_OK) {
    ei_printf("run_classifier failed: %d\n", res);
    delay(1000);
    return;
  }

  size_t best_index = 0;
  float best_score = result.classification[0].value;
  for (size_t ix = 1; ix < EI_CLASSIFIER_LABEL_COUNT; ix++) {
    if (result.classification[ix].value > best_score) {
      best_score = result.classification[ix].value;
      best_index = ix;
    }
  }

  size_t positive_index = EI_CLASSIFIER_LABEL_COUNT;
  for (size_t ix = 0; ix < EI_CLASSIFIER_LABEL_COUNT; ix++) {
    if (strcmp(result.classification[ix].label, kPositiveLabel) == 0) {
      positive_index = ix;
      break;
    }
  }

  float trigger_score = best_score;
  if (positive_index < EI_CLASSIFIER_LABEL_COUNT) {
    trigger_score = result.classification[positive_index].value;
  }

  const bool detected = trigger_score >= kPositiveThreshold;
  digitalWrite(kExternalLedPin, detected ? HIGH : LOW);
  digitalWrite(kBuiltinLedPin, detected ? HIGH : LOW);

  ei_printf("sensor1=%.1f sensor2=%.1f | best=%s(%.3f) | trigger=%.3f | led=%s\n",
            g_features[0],
            g_features[1],
            result.classification[best_index].label,
            best_score,
            trigger_score,
            detected ? "ON" : "OFF");

  for (size_t ix = 0; ix < EI_CLASSIFIER_LABEL_COUNT; ix++) {
    ei_printf("  %s: %.5f\n", result.classification[ix].label, result.classification[ix].value);
  }

#if EI_CLASSIFIER_HAS_ANOMALY == 1
  ei_printf("  anomaly: %.5f\n", result.anomaly);
#endif

  delay(400);
}
