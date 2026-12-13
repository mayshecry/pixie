/*
 * pixie - payload 02 of 14
 * Made by mayshecry
 * Title: Large star-bordered banner
 * Platform: Windows 10 / 11
 * Board: Arduino Leonardo, Micro, Pro Micro, or another ATmega32U4 board
 *
 * What it does:
 *   Opens Notepad and types a larger star-bordered banner.
 * Safety:
 *   Harmless typing demo. Use only on a machine you own or have explicit permission to test.
 */

#include <Keyboard.h>

// Timing
const unsigned long CHAR_DELAY_MS = 35;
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
  typeText("notepad");
  pressEnter();
  delay(1200);
  typeLine("* * * * * * * * * * * * * * * * * * * * * * *");
  typeLine("*                                           *");
  typeLine("*                 P I X I E                 *");
  typeLine("*                                           *");
  typeLine("*          A USB keyboard demo set          *");
  typeLine("*                                           *");
  typeLine("*             Made by mayshecry             *");
  typeLine("*                                           *");
  typeLine("* * * * * * * * * * * * * * * * * * * * * * *");
}

void loop() {
  // The payload runs once in setup().
}
