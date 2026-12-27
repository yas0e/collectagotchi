# Collectagotchi

Firmware for a pocket badge: an ESP32-C3 SuperMini with a 1.3" 240x240 ST7789
screen, two buttons and a small battery.

Every badge has 1 unique creature, then you need to collect the rest:

- The first time it is started it prints YOUR SECRET IMAGE IS..., scrambles
  digits like a slot machine, and lands on its own number. From then on it
  plays that creature's animation.
- Bring two badges close and each collects the other's creature over
  Bluetooth.
- Tapping a secret code on the buttons unlocks the set's hidden entry.
- The last number of every set is blank until the badge's owner draws it, on
  a web page the badge serves itself.

Which creature a badge is comes from its MAC address, so it can't be rerolled.
One firmware binary works for every badge, and a different set is just a
different art image. This repository is the firmware only. It has no art packs,
but the [art pack format](#the-art-pack) is simple and documented below.

Pure C on ESP-IDF, built with PlatformIO.

## Hardware

The screen's header is soldered straight into the SuperMini's left pin row:

| Screen | GND | VCC | SCL | SDA | RES | DC | BLK |
|---|---|---|---|---|---|---|---|
| C3 | G | 3V3 | GPIO4 | GPIO3 | GPIO2 | GPIO1 | GPIO0 |

Two buttons on the case go to ground: **left = GPIO6**, **right = GPIO5**.
The SuperMini's BOOT button (GPIO9) is the third, reachable only with the
case open. The pins are in `include/panel_internal.h`.

## Build and flash

```
python3 -m venv .venv
.venv/bin/pip install platformio
export PATH="$PWD/.venv/bin:$PATH"

make                      # build
make flash                # bootloader + partition table + firmware
make art ART=my_art.bin   # an art pack, to the 'art' partition
make monitor              # serial log
```

`PORT=/dev/cu.usbmodem1101` on any of those picks the serial port. The
Makefile only wraps PlatformIO; `pio run` and `pio run -t upload` work as well.

| Partition | Offset | Size |
|---|---|---|
| nvs | `0x9000` | 20 kB |
| app | `0x10000` | 1 MB |
| art | `0x110000` | 2.9 MB |

A badge with nothing in its art partition shows NO ART and waits.

A badge that has never been started is [boxed](#the-box-state) and has no
serial port while it sleeps.

## Using it

| | |
|---|---|
| hold left | next creature you have unlocked |
| hold right | sleep mode; hold right again to wake |
| left x 3 | Bluetooth for one minute |
| right x 3 | draw mode |
| ? in Morse | the hidden entry |
| BOOT, inside the opened case, held 6 s | wipe the badge |

### Bluetooth

**Tap left 3 times** (gaps under 1.5 s) to run Bluetooth for one minute. It is
off otherwise!

Every badge both advertises and scans, so meeting is symmetric and nothing
ever connects or pairs :-)

### Draw your own creature

**Tap right 3 times** and the badge restarts as a WiFi hotspot named `CCC-`
plus its board ID, showing a password made up for that session. Join it with a
phone and a page should open by itself (if it doesn't: `http://192.168.4.1`). Draw
on the grid, press SEND TO COLLECTAGOTCHI, and the creature appears on the
badge, bouncing. Keep editing and sending for as long as you like.

The page has two modes, and the badge keeps what was sent last:

| | BASIC | PRO |
|---|---|---|
| grid | 24x24 | 48x48 |
| colours | 15, from a fixed palette | any the screen can show (16 bits) |
| choosing one | a row of swatches | a square of every hue from white to black, with a ring where you picked; a slider drains it to greys; the colours you last used; and Pick, which takes one back off the drawing |
| on the badge | bounces | bounces, or stands still with Bounce off |
| size in flash | 672 characters | 4612 bytes |

- **One per badge.** Sending again replaces it, whichever mode it was.
- **It is the last number of the set.**
- **It is never traded.**

Who can draw on a badge: anyone who can read its screen. The hotspot is WPA2, its
password is eight random digits that exist only for that session and only on the
badge's screen (and its serial log), and it accepts one device at a time.

### Battery

There is no wire to measure the cell, so the chip's brownout detector does it
(`src/battery`).

- **PLEASE CHARGE ME.** When the supply really gives out, the badge says so
  and deep-sleeps instead of reboot-looping the cell flat. It wakes on the
  right button, or by itself within five minutes of being plugged into a
  computer. After a wall charger, press the right button.
- **BATTERY LOW.** The screen gives out before the chip does, so every two
  seconds the same detector is borrowed as a voltmeter. Under about
  3.1 V for ten seconds, the art shows BATTERY LOW for a moment.

### The box state

The badge has no power switch, and the reveal plays once. So a badge that has
never shown its creature is **boxed**.

- **Right button** wakes it to the start screen.
- **Left button** on the start screen starts it: the reveal, then the art.

There is no reset on the case buttons, only on the board itself when you open the
case:

- **RST** restarts the badge but wipes nothing.
- **BOOT, held for 6 s while the art plays**, wipes it completely.

## The art pack

The `art` partition holds one pack: a header, a table of animations, and
their frames.

```
header, 12 bytes
  u32  magic       "ARTP"
  u16  version     3 (2 is still read)
  u16  count       number of animations, at most 32
  u32  reserved

count x animation, 32 bytes each
  char label[16]   what the screen shows, e.g. "025"
  u16  w, h        120, 120
  u16  frames
  u16  frame_ms
  u16  flags
  u16  reserved
  u32  offset      of its frame data, from the start of the partition
```

| Flag | | |
|---|---|---|
| `0x0001` | hidden | kept out of the roll |
| `0x0002` | via Morse | unlocked by the button combo |
| `0x0004` | via Bluetooth | unlocked by meeting any other badge |
| `0x0008` | RLE | frames are run-length encoded |

A badge's own creature is picked from the animations that are not hidden, by
a hash of its MAC.

## Art credits

The list of artists who contributed their art to make this project happen!

| Art | Artist |
|---|---|
| 003/also featured on the website's 3D badge | [@ranuncoolus](https://www.instagram.com/ranuncoolus/) |
| 004 | [maryna kharchenko](https://github.com/marynakharchenko) |
| 006 | [@ranuncoolus](https://www.instagram.com/ranuncoolus/) |
| 007 | [@ranuncoolus](https://www.instagram.com/ranuncoolus/) |
| 008 | karina shalabayeva |
| 009 | [@ranuncoolus](https://www.instagram.com/ranuncoolus/) |
| 010 | [@ranuncoolus](https://www.instagram.com/ranuncoolus/) |
| 011 | [@ranuncoolus](https://www.instagram.com/ranuncoolus/) |
| 012 | karina shalabayeva |
| 013 | [@yiziyizi011](https://www.instagram.com/yiziyizi011/) |
