# ESP32-S3 2x2 Button Matrix

This project demonstrates a simple 2x2 button matrix using an ESP32-S3, push buttons, and breadboards.

The circuit is designed and tested in Wokwi. The goal is to understand how keyboard-style matrix scanning works using rows and columns.

## Schematic Design

![2x2 button matrix schematic](image/README/1781828657722.png)

## Components Needed

* 1 ESP32-S3 development board
* 2 half-size breadboards
* 4 push buttons
* Jumper wires
* USB cable for programming the ESP32-S3
* PlatformIO installed on your system
* Wokwi for simulation

## Matrix Layout

The project uses a 2x2 matrix.

```text
          COL1        COL2
          GPIO10      GPIO11

ROW1      btn1        btn2
GPIO4

ROW2      btn3        btn4
GPIO5
```

## Pin Mapping

| Matrix Line | ESP32-S3 GPIO |
| ----------- | ------------- |
| Row 1       | GPIO4         |
| Row 2       | GPIO5         |
| Column 1    | GPIO10        |
| Column 2    | GPIO11        |

## How It Works

The buttons are arranged as a matrix.

Each button connects one row to one column when pressed.

The rows are scanned one at a time:

1. Make all rows inactive.
2. Activate one row by setting it to `OUTPUT LOW`.
3. Read all column pins.
4. If a column reads `LOW`, the button at the active row and that column is pressed.
5. Move to the next row and repeat.

The column pins use `INPUT_PULLUP`.

This means:

```text
Not pressed = HIGH
Pressed     = LOW
```

Inactive rows are set as `INPUT` so they do not affect the column readings.

## Why Rows Are Inactivated

Only one row should be active at a time.

If more than one row stays active, a button from another row can pull a shared column low. Then the code may think the wrong button is pressed.

To avoid this, the code first makes all rows inactive before activating the row being scanned.

## Debounce

The code uses a small debounce delay to avoid false readings caused by button bouncing.

Current debounce value:

```cpp
const unsigned long DEBOUNCE_MS = 20;
```

This means a button state must stay stable for 20 milliseconds before it is accepted as pressed or released.

## Running the Project

Make sure PlatformIO is installed first.

Check PlatformIO:

```bash
pio --version
```

Clean the project:

```bash
pio run -t clean
```

Build the project:

```bash
pio run
```

## Simulation

The simulation can be run using Wokwi.

The Wokwi project uses the schematic from `diagram.json`. Please refer to Wokwi for running and editing the simulation.

## Expected Output

When pressing the buttons, the serial monitor should show messages like:

```text
btn1 PRESSED
btn1 RELEASED

btn2 PRESSED
btn2 RELEASED

btn3 PRESSED
btn3 RELEASED

btn4 PRESSED
btn4 RELEASED
```

## Notes

This is a learning project for understanding how a basic keyboard matrix works.

For larger matrices, the same idea can be extended by adding more rows and columns.
