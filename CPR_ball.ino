/*

Arduino - Vin = 5v
Arduino - Gnd = Gnd
Arduino - D5 = encoder white wire
Arduino - D6 = encoder green wire

*/

#define PIN_A D5
#define PIN_B D6



volatile long position = 0;
volatile uint8_t lastState;

void IRAM_ATTR encoderISR() {
  uint8_t state =
    (digitalRead(PIN_A) << 1) |
     digitalRead(PIN_B);

  int8_t transition = (lastState << 2) | state;

  switch (transition) {
    case 0b0001:
    case 0b0111:
    case 0b1110:
    case 0b1000:
      position++;
      break;

    case 0b0010:
    case 0b0100:
    case 0b1101:
    case 0b1011:
      position--;
      break;
  }

  lastState = state;
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_A, INPUT_PULLUP);
  pinMode(PIN_B, INPUT_PULLUP);

  lastState =
    (digitalRead(PIN_A) << 1) |
     digitalRead(PIN_B);

  attachInterrupt(digitalPinToInterrupt(PIN_A), encoderISR, CHANGE);
  attachInterrupt(digitalPinToInterrupt(PIN_B), encoderISR, CHANGE);
}

void loop() {
  static long lastPos = 0;

  noInterrupts();
  long pos = position;
  interrupts();

  if (pos != lastPos) {
    float degrees = pos * 360.0 / 2400.0;
    Serial.println(degrees, 3);
    lastPos = pos;
  }
}