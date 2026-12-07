// Seven-segment display driver controlled by a push button.
//
// Wiring:
// Segments A-G -> Arduino digital pins 2-8 (each via 330 ohm resistor)
// DP (decimal) -> pin 9 (unused but configured as output)
// Button       -> pin 10 and GND (uses the internal pull-up resistor)
//
// Behavior: each button press advances the display by one digit, 0-9, then wraps to 0.

#define SEG_A  2
#define SEG_B  3
#define SEG_C  4
#define SEG_D  5
#define SEG_E  6
#define SEG_F  7
#define SEG_G  8
#define SEG_DP 9

// Bit positions:  6 5 4 3 2 1 0
// Segment names:  G F E D C B A
const byte DIGITS[10] = {
  0b0111111,  // 0
  0b0000110,  // 1
  0b1011011,  // 2
  0b1001111,  // 3
  0b1100110,  // 4
  0b1101101,  // 5
  0b1111101,  // 6
  0b0000111,  // 7
  0b1111111,  // 8
  0b1101111,  // 9
};

const int SEG_PINS[7] = { SEG_A, SEG_B, SEG_C, SEG_D, SEG_E, SEG_F, SEG_G };
const int BUTTON_PIN = 10;

const unsigned long DEBOUNCE_MS = 50;

int currentDigit = 0;
int lastReading = HIGH;  // pull-up: HIGH = released, LOW = pressed
int stableState = HIGH;
unsigned long lastChangeTime = 0;

void printNumber(unsigned int n) {
  if (n > 9) return;
  byte mask = DIGITS[n];
  for (int i = 0; i < 7; i++) {
    digitalWrite(SEG_PINS[i], (mask >> i) & 1);
  }
}

void setup() {
  for (int i = 0; i < 7; i++) {
    pinMode(SEG_PINS[i], OUTPUT);
  }
  pinMode(SEG_DP, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  Serial.begin(9600);
  printNumber(currentDigit);
}

void loop() {
  int reading = digitalRead(BUTTON_PIN);

  // Restart the debounce timer whenever the raw reading changes.
  if (reading != lastReading) {
    lastChangeTime = millis();
  }

  // Accept the reading once it has stayed the same for DEBOUNCE_MS.
  if (millis() - lastChangeTime > DEBOUNCE_MS && reading != stableState) {
    stableState = reading;

    // Act only on the press (HIGH to LOW), not on the release.
    if (stableState == LOW) {
      currentDigit = (currentDigit + 1) % 10;
      printNumber(currentDigit);
      Serial.print("Digit: ");
      Serial.println(currentDigit);
    }
  }

  lastReading = reading;
}
