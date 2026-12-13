# Disclaimer and acceptable use

`pixie` is a small educational collection of USB keyboard-injection demos, made by mayshecry. This document explains the risks, the limits of the included payloads, and the conditions under which they should be used. Read it before running any payload.

## What keystroke injection is

A USB keyboard-injection device presents itself to a computer as a standard keyboard. The host accepts keystrokes from it without asking whether those keys came from a physical keyboard. A payload is simply a sequence of keystrokes and delays.

The same mechanism is used for accessibility tools, repetitive-task automation, and software testing. It is also used by malware and malicious USB devices. The technique itself is neutral; the intent and the payload determine whether a particular use is acceptable.

The payloads in this repository are written to be harmless demonstrations. That is a statement about their content and intent, not a guarantee that every environment is safe. A keystroke can land in an unexpected window, a dialog can be dismissed, and a lock screen can interrupt work. The person running the payload is responsible for choosing the target and the timing.

## What this collection does and does not do

The included payloads:

- open Notepad on Windows or TextEdit on macOS and type ASCII banners or a short paragraph;
- open Calculator, the About Windows dialog, or a simple web page;
- display a small message box on Windows using built-in PowerShell;
- toggle CapsLock twice in a Notepad window;
- lock the Windows or macOS session; and
- demonstrate a repeated typing loop and a maximum-speed typing test.

The included payloads do not:

- read files, keystrokes, clipboard contents, or screen contents;
- send captured data to a remote server or exfiltrate information;
- install software, drivers, or startup items;
- create or modify user accounts or passwords;
- disable antivirus, endpoint protection, or other security tools;
- establish persistence, remote access, or a backdoor;
- format drives, delete files, shut down, reboot, or change firmware;
- exploit a vulnerability in the operating system or an application; or
- capture audio, video, or screenshots.

The message-box payload runs a PowerShell command, but only to display a local dialog. It does not download or execute remote code. If PowerShell is restricted by policy, the dialog will not appear; no setting is changed.

## Risks to consider

**Wrong-window input.** A keyboard-injection payload types into whatever window has focus. If the target window changes while the payload is running, keystrokes can go somewhere unintended. This can close a dialog, alter a form, or trigger an unexpected action. The included payloads use delays to reduce the chance, but they cannot eliminate it.

**Lock-screen interruption.** Payloads 04, 05, and 14 lock the session. A lock screen can interrupt a presentation, a timed test, a remote session, or a user who is in the middle of work. Make sure you can unlock the machine before running them. Locking the screen is not destructive, but it is disruptive.

**Unsaved work.** The included payloads do not close Notepad or TextEdit, and they do not save files. They do type into whatever window has focus, so an accidental keystroke could still affect an unsaved document. Test on a machine where an interruption is acceptable.

**Dropped or altered characters.** Very fast typing can exceed what the host application can process. Characters may be dropped, merged, or reordered. Keyboard layout differences can also change symbols. A payload that produces an unexpected string is not necessarily broken; it may be a timing or layout issue.

**Security software.** Endpoint protection may flag USB keyboard devices or automation tools. That is a property of the technique, not evidence that this particular payload is malicious. Use a test machine with the appropriate permissions.

**Physical and safety-critical systems.** Do not use these payloads on medical devices, industrial controllers, laboratory equipment, vehicles, building-access systems, emergency-response systems, or any machine where an unexpected keystroke could affect physical safety. The same applies to shared kiosks and public terminals.

## Authorized-use checklist

Before running any payload, confirm all of the following:

```text
[ ] I own this machine, or I have explicit permission from the person responsible for it.
[ ] The machine is not shared, production-critical, or used for safety-critical work.
[ ] I have a reliable way to unlock the screen or recover the session.
[ ] I have tested the payload on a spare machine or an isolated virtual machine first.
[ ] I will stop immediately if anything unexpected happens.
```

If you are unsure whether an action is permitted, do not run the payload. "It is only a demo" is not a substitute for authorization.

## Legal and policy considerations

Unauthorized access to computer systems is illegal in many jurisdictions, and computer-misuse laws can apply even when a device causes no damage. Company policies may prohibit USB devices, keyboard automation, or security testing on machines you are otherwise allowed to use.

This repository does not grant permission to use its payloads on any system. Permission must come from the system owner or from someone authorized to grant it. The presence of a payload in a public repository does not make its use on a particular machine acceptable.

This document is not legal advice. If you need a formal legal opinion, consult a qualified attorney or your organization's security or legal team.

## Privacy

The included payloads do not capture or transmit keystrokes, files, or screen contents. Do not add logging, screenshot, keylogging, or exfiltration code to this collection. If you test on a machine that contains sensitive data, use a clean test account or an isolated VM. Even a harmless-looking payload can expose information if it types into the wrong window.

## Testing environment

A spare laptop, a disposable virtual machine, or a dedicated test partition is the safest place to try these payloads. Take a snapshot or backup before testing. Keep the recovery password or unlock method available. Avoid testing on your daily driver, a shared workstation, or a machine you are about to need.

If a payload behaves unexpectedly, disconnect the USB device first. Close any window that was opened, or restart the machine if necessary. Do not keep rerunning a payload that is producing unexpected input.

## Third-party names

This project is not affiliated with Hak5, Arduino, Microsoft, or Apple. USB Rubber Ducky and DuckyScript are trademarks of Hak5 LLC. Arduino is a trademark of Arduino SA. Windows and macOS are trademarks of Microsoft and Apple. Product names are used for identification only.

## Warranty

The payloads and documentation are provided as-is, without warranty of any kind. The authors and contributors are not responsible for damage, data loss, interrupted work, or legal consequences arising from their use. You are solely responsible for deciding whether, where, and how to run them.
