# pixie

A small, deliberately harmless collection of USB keyboard-injection demos, made by mayshecry.

`pixie` contains 14 payloads. Each payload is supplied in two forms:

- a DuckyScript file (`.txt`) for a USB Rubber Ducky or another compatible HID keyboard; and
- an Arduino sketch (`.ino`) for an ATmega32U4 board such as an Arduino Leonardo, Arduino Micro, or Pro Micro.

In total, the repository contains 28 script files: 14 DuckyScript files and 14 Arduino sketches.

Every payload is a demonstration of typing, opening a harmless window, or locking the screen. None of them steals files, installs software, changes passwords, disables security tools, or exfiltrates data from the machine. The goal is a readable, testable set of examples that you can adapt for your own authorized demos.

> **Before you run anything**
>
> These payloads use keystroke injection. The device pretends to be a keyboard, so every keystroke goes to whatever window currently has focus. Use them only on computers you own or have explicit permission to test. Running them on someone else's machine without consent is intrusive, can interrupt their work, and may violate company policy or the law.
>
> Payloads 04, 05, and 14 lock the screen. Make sure you know the local username and password (or how to unlock the device) before running them. Test on a spare machine or an isolated virtual machine first.

Keystroke injection is the same basic technique used by malicious USB attacks. The difference here is the content and intent: these particular payloads are non-destructive demos. Do not add credential theft, persistence, file destruction, or data exfiltration to this collection. The presence of a harmless payload does not make keystroke injection appropriate in every context.

## The 14 payloads

| # | Payload | Platform | What it does |
|---:|---|---|---|
| 01 | [Banner in Notepad](payloads/01-banner-classic/) | Windows 10 / 11 | Opens Notepad and types a bordered ASCII banner. |
| 02 | [Large star-bordered banner](payloads/02-banner-large/) | Windows 10 / 11 | Opens Notepad and types a larger star-bordered banner. |
| 03 | [Banner in TextEdit](payloads/03-banner-mac/) | macOS | Opens TextEdit and types a bordered ASCII banner. |
| 04 | [Lock Windows](payloads/04-lock-windows/) | Windows 10 / 11 | Locks the session with the Windows key plus L. |
| 05 | [Lock macOS](payloads/05-lock-mac/) | macOS | Locks the session with Control plus Command plus Q. |
| 06 | [Harmless message box](payloads/06-messagebox/) | Windows 10 / 11 | Opens a small message box using the built-in PowerShell host. |
| 07 | [Calculator demo](payloads/07-calculator/) | Windows 10 / 11 | Opens Calculator and types `2+2=` into the display. |
| 08 | [About Windows](payloads/08-winver/) | Windows 10 / 11 | Opens the About Windows dialog with `winver`. |
| 09 | [Open example.com](payloads/09-open-example/) | Windows 10 / 11 | Opens `https://example.com` in the default browser. |
| 10 | [Paragraph typing](payloads/10-paragraph/) | Windows 10 / 11 | Opens Notepad and types a short paragraph with natural pauses. |
| 11 | [Maximum-speed typing](payloads/11-max-speed/) | Windows 10 / 11 | Types with no deliberate per-character delay. |
| 12 | [Loop demo](payloads/12-loop/) | Windows 10 / 11 | Repeats the word `pixie` six times; the loop body is visible in the source. |
| 13 | [CapsLock toggle](payloads/13-capslock/) | Windows 10 / 11 | Toggles CapsLock twice to show the keyboard state change. |
| 14 | [Farewell and lock](payloads/14-finale/) | Windows 10 / 11 | Types a short farewell, waits, then locks the Windows session. |

Each numbered folder contains one `.txt` file and one `.ino` file with the same payload. The `.txt` file is the DuckyScript source; the `.ino` file is the Arduino version.

## Repository layout

```text
pixie/
|-- README.md
|-- DISCLAIMER.md
|-- .gitignore
`-- payloads/
    |-- 01-banner-classic/
    |   |-- 01-banner-classic.txt
    |   `-- 01-banner-classic.ino
    |-- 02-banner-large/
    |   |-- 02-banner-large.txt
    |   `-- 02-banner-large.ino
    |-- ...
    `-- 14-finale/
        |-- 14-finale.txt
        `-- 14-finale.ino
```

## Requirements

### For the DuckyScript files

- A USB Rubber Ducky or another HID device that accepts DuckyScript.
- DuckEncoder, or the encoder supplied with your device.
- A microSD card if your device uses one.
- A test machine you can afford to have briefly interrupted.

### For the Arduino sketches

- An Arduino Leonardo, Arduino Micro, Pro Micro, or another ATmega32U4 board.
- The Arduino IDE 2.x, or Arduino CLI if you prefer the command line.
- A USB data cable. Some cables are power-only and will not let the board enumerate as a keyboard.
- A test machine.

An Arduino Uno, Nano, or other ATmega328P board does not have native USB HID support and will not act as a keyboard without additional hardware. The sketches in this repository are written for ATmega32U4 boards.

## Using the DuckyScript files

1. Open the `.txt` file in a plain-text editor. The included files use printable ASCII only.
2. Encode the file with DuckEncoder. In the DuckEncoder GUI, choose the payload, click Encode, and copy the resulting `inject.bin` to the root of the microSD card.
3. Insert the card, connect the device to the target USB port, and wait for the host to recognize it. The payload starts automatically.
4. Unplug the device when you are finished.

If your compatible device uses a different encoder, keep the same key names and payload structure. The scripts use standard DuckyScript commands: `DEFAULTDELAY`, `DELAY`, `STRING`, `ENTER`, `SPACE`, `CAPSLOCK`, and modifier combinations such as `GUI r`.

## Using the Arduino sketches

1. Install the Arduino IDE and connect the board to your computer.
2. Select the board and port: `Tools > Board > Arduino Leonardo` (or `Arduino Micro` / `Pro Micro`), then `Tools > Port`.
3. Open the `.ino` file and upload it.
4. Disconnect the board, then connect it to the target USB port. The sketch waits about three seconds for USB enumeration, then runs once. The board starts the payload as soon as it is powered, so do not connect it to a machine you do not intend to run it on.
5. To run it again, press the reset button or unplug and reconnect the board. Uploading a new sketch replaces the current firmware.

The sketches use the built-in `Keyboard` library. No extra libraries are required. The payload code lives in `setup()`; `loop()` is intentionally empty so the payload does not repeat forever.

## Timing and reliability

USB keyboards are not instant. The host needs time to enumerate the device, open a window, and give it focus. The payloads include delays for those steps; if a payload runs too early on your machine, increase the `DELAY` values in the DuckyScript file or the `delay()` calls in the Arduino sketch.

`CHAR_DELAY_MS` in each Arduino sketch controls the pause between characters. `LINE_DELAY_MS` controls the pause after Enter. Lower values type faster. Zero is as fast as the board and host allow; at that speed, some applications can drop characters. The maximum-speed payload is intentionally aggressive and is meant to show the limit, not to guarantee perfect output.

DuckyScript timing is controlled with `DEFAULTDELAY` and explicit `DELAY` commands. Keep individual `STRING` lines under about 256 characters; some encoders truncate longer lines. The included banner lines are deliberately short.

Both DuckyScript and Arduino HID output follow the target machine's active keyboard layout. The payloads are written with US-style layouts in mind. On AZERTY, QWERTZ, or another layout, some symbols may produce different characters.

## Customizing a payload

- Edit the text inside `STRING` lines (DuckyScript) or `typeText` / `typeLine` calls (Arduino).
- Change `DELAY` values to match a slower or faster machine.
- Add or remove repeated blocks in the loop payload. The DuckyScript version repeats an explicit block six times; the Arduino version uses a `for` loop.
- Keep new banner lines within the border width and ASCII-only.
- Keep payloads ASCII-only. The Arduino `Keyboard` library sends keycodes, not Unicode; non-ASCII characters depend on the host keyboard layout and are not portable.
- Add a new numbered folder and a row to the table above if you add a payload.

The included payloads avoid quotation marks and backslashes in banner text because some DuckyScript encoders handle those characters inconsistently. The message-box payload does use quotes, but it is a single command string rather than banner art.

## Troubleshooting

**Nothing happens.** Wait at least three to five seconds after connecting the device. Try another USB port, another cable, and another machine. On Arduino boards, confirm that the correct board and port are selected and that the upload completed.

**The wrong window receives the input.** Close the window that was opened, wait for the intended window to regain focus, and run the payload again. You can also add a longer `DELAY` after the window-opening shortcut.

**Characters are missing or scrambled.** Reduce the typing speed. In Arduino, increase `CHAR_DELAY_MS`. In DuckyScript, add short `DELAY` commands between lines or use fewer characters per `STRING`. Also check the target keyboard layout.

**Windows locks immediately.** Press a key, then sign in with your normal password. If you use a PIN or Windows Hello, unlock with that method. The payload only sends `Win+L`; it does not change your password or account settings.

**macOS locks immediately.** Press a key or move the mouse, then sign in normally. If the screen does not respond, reconnect the USB cable and try again.

**The PowerShell message box does not appear.** Some organizations restrict PowerShell execution. The payload uses only built-in Windows components and does not change any settings; if the dialog is blocked, nothing happens.

**Calculator does not accept input.** Close any other Calculator windows and run the payload again. On Windows 11, make sure Calculator is in Standard mode; scientific mode still evaluates `2+2=`, but the display may look different.

**The browser does not open.** Check the network connection and the default browser setting. You can change the URL in the payload to another page you choose.

**TextEdit does not open on macOS.** Spotlight search can take longer than expected on a cold boot. Close Spotlight, wait a few seconds, and run the payload again. You can also edit the `typeText("TextEdit")` line to use a different text editor.

## Safety, ethics, and legal use

These payloads are intended for education, demos, and testing on systems you control. Do not use them to access a computer you do not own or lack permission to test. Do not use them to bypass security controls, impersonate someone, or disrupt services. If you are unsure whether you have permission, do not run the payload.

The full notice is in [DISCLAIMER.md](DISCLAIMER.md). It covers the risks of keystroke injection, the limits of this collection, and a short authorized-use checklist.

## Warranty

The payloads are provided as-is, without warranty of any kind. You are responsible for how they are configured, where they are used, and whether that use complies with the laws and policies that apply to you.

## Attribution

pixie is made by mayshecry. This project is not affiliated with Hak5, Arduino, Microsoft, or Apple. USB Rubber Ducky and DuckyScript are trademarks of Hak5 LLC. Arduino is a trademark of Arduino SA. Windows and macOS are trademarks of Microsoft and Apple. Product names are used for identification only.
