#pragma once

// 调整成你在 Edge Impulse 里定义的“触发类”标签名。
// 例如 trigger / active / abnormal / gesture_on。
constexpr char kPositiveLabel[] = "trigger";

// 当触发类置信度高于该阈值时点亮 LED。
constexpr float kPositiveThreshold = 0.70f;

constexpr int kSensor1Pin = 26;
constexpr int kSensor2Pin = 27;
constexpr int kExternalLedPin = 22;
constexpr int kBuiltinLedPin = LED_BUILTIN;
