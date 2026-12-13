/*
 * pixie - payload 06 of 14
 * Made by mayshecry
 * Title: Harmless message box
 * Platform: Windows 10 / 11
 * Board: Arduino Leonardo, Micro, Pro Micro, or another ATmega32U4 board
 *
 * What it does:
 *   Opens a harmless message box using the built-in PowerShell host.
 * Safety:
 *   Uses only built-in Windows components. If PowerShell is restricted by policy, the dialog will not appear; nothing is changed.
 */

#include <Keyboard.h>

// Timing
const unsigned long CHAR_DELAY_MS = 30;
const unsigned long LINE_DELAY_MS = 100;

// Type a string without pressing Enter.
void typeText(const char* text) {
  for (const char* p = text; *p != '\0'; ++p) {
    Keyboard.print(*p);
    delay(CHAR_DELAY_MS);
  }
}

// Type one line and press Enter.
void typeLine(const char* line) {
  typeText(line);
  Keyboard.write(KEY_RETURN);
  delay(LINE_DELAY_MS);
}

void pressEnter() {
  Keyboard.write(KEY_RETURN);
  delay(150);
}

void combo1(uint8_t modifier, char key) {
  Keyboard.press(modifier);
  Keyboard.press(key);
  delay(120);
  Keyboard.releaseAll();
  delay(250);
}

void combo2(uint8_t modifier1, uint8_t modifier2, char key) {
  Keyboard.press(modifier1);
  Keyboard.press(modifier2);
  Keyboard.press(key);
  delay(120);
  Keyboard.releaseAll();
  delay(250);
}

void pressKey(uint8_t key) {
  Keyboard.press(key);
  delay(80);
  Keyboard.release(key);
  delay(120);
}

void setup() {
  // Wait for the USB host to enumerate the board.
  delay(3000);
  Keyboard.begin();
  delay(500);

  combo1(KEY_LEFT_GUI, 'r');
  delay(700);
  typeText("powershell -NoProfile -Command \"[System.Windows.MessageBox]::Show('Hello from a USB device!','pixie')\"");
  pressEnter();
  delay(3000);
}

void loop() {
  // The payload runs once in setup().
}
