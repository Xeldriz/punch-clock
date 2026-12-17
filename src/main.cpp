#include <Arduino.h>
#include <Keypad.h>
#include <SPI.h>
#include <GxEPD2_3C.h>
#include <Fonts/FreeSansBold12pt7b.h>

// Keypad pins (R1-R4 on left; C1-C4 with C2=13, C3=14)
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};
byte rowPins[ROWS] = {32, 33, 25, 26};
byte colPins[COLS] = {27, 13, 14, 19};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// E-Paper pins (VSPI: CLK=18, MOSI=23, CS=5, DC=17, RST=16, BUSY=4)
GxEPD2_3C<GxEPD2_290_C90c, GxEPD2_290_C90c::HEIGHT> display(
  GxEPD2_290_C90c(/*CS=*/ 5, /*DC=*/ 17, /*RST=*/ 16, /*BUSY=*/ 4)
);

String currentInput = "";
String savedNumber = "";

void refreshScreen(const char* statusLabel) {
  display.setRotation(1);
  display.setFullWindow();

  display.firstPage();
  do {
    display.fillScreen(GxEPD_WHITE);

    // Header bar
    display.setFont(nullptr);
    display.setTextSize(1);
    display.setTextColor(GxEPD_RED);
    display.setCursor(10, 10);
    display.print("STATUS: ");
    display.print(statusLabel);
    display.drawFastHLine(10, 24, 276, GxEPD_BLACK);

    // Main saved number
    display.setFont(&FreeSansBold12pt7b);
    display.setTextColor(GxEPD_BLACK);
    display.setCursor(10, 62);
    display.print("Saved: ");
    if (savedNumber.length() == 0) {
      display.print("(none)");
    } else {
      display.print(savedNumber);
    }

    // Footer hint
    display.setFont(nullptr);
    display.setTextSize(1);
    display.setTextColor(GxEPD_BLACK);
    display.setCursor(10, 108);
    display.print("0-9: type | A: accept | D: reset | *: clear");
  } while (display.nextPage());

  display.powerOff();
}

void setup() {
  Serial.begin(115200);
  delay(200);

  display.init(115200, true, 50, false);
  refreshScreen("READY");
  Serial.println("Type digits, press A to save/show, press D to reset");
}

void loop() {
  char key = keypad.getKey();
  if (!key) {
    return;
  }

  if (key >= '0' && key <= '9') {
    if (currentInput.length() < 4) {
      currentInput += key;
      Serial.print("Buffer: ");
      Serial.println(currentInput);
    } else {
      Serial.println("Already at 4 digits (press A to save or * to clear)");
    }
  } else if (key == '*') {
    currentInput = "";
    Serial.println("Input buffer cleared");
  } else if (key == 'A') {
    if (currentInput.length() > 0) {
      savedNumber = currentInput;
      currentInput = "";
    }
    Serial.print("Showing saved number: ");
    Serial.println(savedNumber.length() ? savedNumber : "(none)");
    refreshScreen("SAVED");
  } else if (key == 'D') {
    savedNumber = "";
    currentInput = "";
    Serial.println("Reset saved number");
    refreshScreen("RESET");
  } else {
    Serial.print("Unused key: ");
    Serial.println(key);
  }
}