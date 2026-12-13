/*
 * pixie - payload 11 of 14
 * Made by mayshecry
 * Title: Maximum-speed typing
 * Platform: Windows 10 / 11
 * Board: Arduino Leonardo, Micro, Pro Micro, or another ATmega32U4 board
 *
 * What it does:
 *   Opens Notepad and types a long line with no deliberate per-character delay.
 * Safety:
 *   Very fast typing can drop characters on some hosts. That is a timing limit, not a malfunction.
 */

#include <Keyboard.h>

// Timing
const unsigned long CHAR_DELAY_MS = 0;
const unsigned long LINE_DELAY_MS = 0;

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
  typeText("notepad");
  pressEnter();
  delay(1200);
  typeLine("This payload types as quickly as the USB connection allows.");
  typeLine("Some systems may drop characters at this speed; that is a timing limit, not a failure.");
  typeLine("If you see missing letters, slow the script down or try another USB port.");
}

void loop() {
  // The payload runs once in setup().
}
