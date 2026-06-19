#include <Arduino.h>

// --------------------
// Pin configuration
// --------------------
// Matrix rows
#define ROW1_PIN 4
#define ROW2_PIN 5

// Matrix columns
#define COL1_PIN 10
#define COL2_PIN 11

#define BAUDRATE 115200

// Debounce time:
// A button state must stay unchanged for this long before we accept it.
// 10-20ms is usually good for keyboard/button scanning.
const unsigned long DEBOUNCE_MS = 20;

// --------------------
// Matrix definition
// --------------------
// 2x2 button matrix:
//
//           COL1       COL2
//           GPIO10     GPIO11
//
// ROW1      btn1       btn2
// GPIO4
//
// ROW2      btn3       btn4
// GPIO5
//
const int ROW_PINS[] = {ROW1_PIN, ROW2_PIN};
const int COL_PINS[] = {COL1_PIN, COL2_PIN};

const int ROW_COUNT = 2;
const int COL_COUNT = 2;

const char* BUTTON_NAMES[ROW_COUNT][COL_COUNT] = {{"btn1", "btn2"},
                                                  {"btn3", "btn4"}};

// --------------------
// Button state tracking
// --------------------
// lastRawReading:
//   The most recent raw electrical reading from the pin.
//   HIGH = not pressed, LOW = pressed.
//
// buttonState:
//   The accepted stable/debounced state.
//
// lastChangeTime:
//   The time when the raw reading last changed.
//   Used to decide whether the new state has been stable long enough.
//
int lastRawReading[ROW_COUNT][COL_COUNT];
int buttonState[ROW_COUNT][COL_COUNT];
unsigned long lastChangeTime[ROW_COUNT][COL_COUNT];

// Make every row inactive.
//
// Inactive row = INPUT mode.
// This makes the pin high impedance, almost like it is disconnected.
//
// This is important because only one row should be active LOW at a time.
// If old rows stay LOW, a pressed button on another row can make the
// scanner think the wrong button is pressed.
void setAllRowsInactive() {
  for (int row = 0; row < ROW_COUNT; row++) {
    pinMode(ROW_PINS[row], INPUT);
  }
}

// Activate one row for scanning.
//
// Active row = OUTPUT LOW.
// Columns are INPUT_PULLUP, so when a button in this row is pressed,
// it connects the column to LOW.
void activateRow(int row) {
  setAllRowsInactive();

  pinMode(ROW_PINS[row], OUTPUT);
  digitalWrite(ROW_PINS[row], LOW);
}

// Read one button position in the matrix and apply debounce.
//
// row + col identifies one button.
// Example:
//   row 0, col 0 = btn1
//   row 0, col 1 = btn2
//   row 1, col 0 = btn3
//   row 1, col 1 = btn4
void readButton(int row, int col) {
  int rawReading = digitalRead(COL_PINS[col]);

  // If the raw reading changed, restart the debounce timer.
  if (rawReading != lastRawReading[row][col]) {
    lastRawReading[row][col] = rawReading;
    lastChangeTime[row][col] = millis();
  }

  // Only accept the new state if it has stayed stable long enough.
  if ((millis() - lastChangeTime[row][col]) > DEBOUNCE_MS) {
    if (rawReading != buttonState[row][col]) {
      buttonState[row][col] = rawReading;

      Serial.print(BUTTON_NAMES[row][col]);

      if (buttonState[row][col] == LOW) {
        Serial.println(" PRESSED");
      } else {
        Serial.println(" RELEASED");
      }
    }
  }
}

void setup() {
  Serial.begin(BAUDRATE);

  // Start with all rows inactive.
  // No row should drive LOW until we intentionally scan it.
  setAllRowsInactive();

  // Columns use internal pull-up resistors.
  //
  // Not pressed = HIGH
  // Pressed     = LOW, because active row connects the column to LOW
  for (int col = 0; col < COL_COUNT; col++) {
    pinMode(COL_PINS[col], INPUT_PULLUP);
  }

  // Initialize button states.
  //
  // Before detecting changes, we first read the current state of every button.
  // This prevents fake "pressed" or "released" messages at startup.
  for (int row = 0; row < ROW_COUNT; row++) {
    activateRow(row);
    delayMicroseconds(50);  // tiny settle time after changing row state

    for (int col = 0; col < COL_COUNT; col++) {
      int reading = digitalRead(COL_PINS[col]);

      lastRawReading[row][col] = reading;
      buttonState[row][col] = reading;
      lastChangeTime[row][col] = 0;
    }
  }

  // Leave the matrix idle safely.
  setAllRowsInactive();

  Serial.println("[Setup] Testing 2x2 button matrix");
}

void loop() {
  // Scan each row one at a time.
  //
  // The rule:
  //   current row = LOW
  //   all other rows = inactive
  //   read all columns
  //
  // If a column reads LOW, then the button at current row + that column
  // is currently pressed.
  for (int row = 0; row < ROW_COUNT; row++) {
    activateRow(row);
    delayMicroseconds(50);  // small electrical settle time

    for (int col = 0; col < COL_COUNT; col++) {
      readButton(row, col);
    }
  }

  // Optional safety: leave all rows inactive after each full scan.
  setAllRowsInactive();
}
