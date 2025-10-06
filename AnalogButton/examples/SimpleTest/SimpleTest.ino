#include <AnalogButton.h>

const int BUTTON_PIN = 34;
const int THRESHOLD = 2000;

AnalogButton analogButton(BUTTON_PIN, THRESHOLD);

void setup() {
  Serial.begin(115200);
  Serial.println("Starte MultiPress-Test...");

  analogButton.onClick([]() {
    Serial.println("Einfacher Klick erkannt!");
  });

  analogButton.onDoubleClick([]() {
    Serial.println("Doppelklick erkannt!");
  });

  analogButton.onLongPress([]() {
    Serial.println("Langer Tastendruck erkannt!");
  });

  analogButton.onMultiPress([](uint8_t count) {
    Serial.printf("%u-fach Klick erkannt!\n", count);
  });
}

void loop() {
  analogButton.update();
  delay(5);
}
