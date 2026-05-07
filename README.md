# Keyer In The Rye

An iambic CW keyer built on the Raspberry Pi Pico and fabricated on a breadboard.

![image](./assets/keyer_in_the_rye_v1.jpg)
<sub>Design during initial testing. Paddles 3.5mm port, and possibly a speaker soon to come!</sub>

- Iambic paddle input
- Sidetone generation
- CW key control
- Serial text-to-Morse transmission
- Default welcome message

---

# Features

## CW Keyer

- Dit / Dah paddle inputs
- Adjustable WPM timing
- Sidetone audio generation using PWM
- LED activity indication during keying
- Iambic squeeze support
- PTT hang timer

## Morse Playback

The firmware can automatically play Morse messages through:

- Sidetone
- LED
- PTT output

Startup message example:

```text
CQ CQ DE AF0FR
```

---

# USB Serial Console

USB serial is enabled for:

- Interactive text-to-Morse input
- Runtime debugging
- Status messages

Example:

```text
================================
 KEYER IN THE RYE
 Version: 0.1.1
 Iambic CW Keyer Starting
================================
WPM: 20
Unit time: 60 ms

PLAYING MESSAGE: CQ CQ DE AF0FR
C : -.-.
Q : --.-

C : -.-.
Q : --.-

D : -..
E : .

A : .-
F : ..-.
0 : -----
F : ..-.
R : .-.

Type text and press Enter to send as Morse.
Press BOOTSEL to replay welcome message.

PTT RELEASE
---- Sent utf8 encoded message: "TEST\r\n" ----
TEST
SERIAL MORSE: TEST
PLAYING MESSAGE: TEST
T : -
E : .
S : ...
T : -

PTT RELEASE
```

Press Enter and the Pico will transmit the message as Morse code.

---

# Hardware

## Target Platform

- Raspberry Pi Pico

## Current GPIO Assignments

| Function | GPIO |
|---|---|
| Dit Paddle | GP13 |
| Dah Paddle | GP14 |
| PTT Output | GP15 |
| Sidetone PWM | GP16 |
| CW Key Signal | GP17 |
| Activity LED | Onboard LED |

*Note: The CW key output is a logic-level signal intended to drive an interface circuit, not a radio directly.

---

# BOOTSEL Replay

Pressing the Pico BOOTSEL button while running replays the welcome message.

Example:

```text
CQ CQ DE AF0FR
```

---

# Roadmap

- At pot. to control WPM.

# License

MIT License