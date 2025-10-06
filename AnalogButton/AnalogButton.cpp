#include "AnalogButton.h"

AnalogButton::AnalogButton(int pin, int threshold)
    : _pin(pin), _threshold(threshold) {}

void AnalogButton::onClick(void (*cb)()) { _clickCb = cb; }
void AnalogButton::onDoubleClick(void (*cb)()) { _dblClickCb = cb; }
void AnalogButton::onLongPress(void (*cb)()) { _longCb = cb; }
void AnalogButton::onMultiPress(void (*cb)(uint8_t count)) { _multiCb = cb; }

void AnalogButton::setDebounceTime(unsigned long ms) { _debounceTime = ms; }
void AnalogButton::setClickTimeout(unsigned long ms) { _clickTimeout = ms; }
void AnalogButton::setLongPressTime(unsigned long ms) { _longPressTime = ms; }

bool AnalogButton::isPressed() {
  return analogRead(_pin) > _threshold;
}

void AnalogButton::update() {
  int value = analogRead(_pin);
  bool pressed = (value > _threshold);
  unsigned long now = millis();

  switch (_state) {
    case BTN_IDLE:
      if (pressed && (now - _lastDebounce > _debounceTime)) {
        _state = BTN_DOWN;
        _pressTime = now;
        _lastDebounce = now;
      }
      break;

    case BTN_DOWN:
      if (!pressed) {
        _state = BTN_UP;
        _releaseTime = now;
      } else if (pressed && (now - _pressTime > _longPressTime)) {
        _state = BTN_LONG;
        if (_longCb) _longCb();
      }
      break;

    case BTN_UP:
      _clickCount++;
      _clickStart = now;
      _waitingForClicks = true;
      _state = BTN_IDLE;
      break;

    case BTN_LONG:
      if (!pressed) _state = BTN_IDLE;
      break;
  }

  // 🆕 Klick-Auswertung
  if (_waitingForClicks && (now - _clickStart > _clickTimeout)) {
    if (_clickCount == 1 && _clickCb) _clickCb();
    else if (_clickCount == 2 && _dblClickCb) _dblClickCb();

    // MultiPress immer aufrufen, wenn mehr als 2 Klicks
    if (_multiCb && _clickCount > 2) {
      _multiCb(_clickCount);
    }

    _clickCount = 0;
    _waitingForClicks = false;
  }
}
