#pragma once
#include <Arduino.h>

enum ButtonState {
  BTN_IDLE,
  BTN_DOWN,
  BTN_UP,
  BTN_LONG
};

class AnalogButton {
public:
  AnalogButton(int pin, int threshold);

  void onClick(void (*cb)());
  void onDoubleClick(void (*cb)());
  void onLongPress(void (*cb)());
  void onMultiPress(void (*cb)(uint8_t count)); // 🆕 MultiPress-Callback

  void update();

  void setDebounceTime(unsigned long ms);
  void setClickTimeout(unsigned long ms);
  void setLongPressTime(unsigned long ms);

  bool isPressed();

private:
  int _pin;
  int _threshold;
  ButtonState _state = BTN_IDLE;

  unsigned long _pressTime = 0;
  unsigned long _releaseTime = 0;
  unsigned long _lastDebounce = 0;
  unsigned long _clickStart = 0;

  bool _waitingForClicks = false;
  uint8_t _clickCount = 0;

  unsigned long _debounceTime = 30;
  unsigned long _clickTimeout = 400;
  unsigned long _longPressTime = 800;

  void (*_clickCb)() = nullptr;
  void (*_dblClickCb)() = nullptr;
  void (*_longCb)() = nullptr;
  void (*_multiCb)(uint8_t count) = nullptr; // 🆕 Callback mit Klickanzahl
};
