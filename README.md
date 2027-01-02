# PaceLights

## Overview

If I want to run a 70-second lap and I come through the first 200 meters in 33 seconds, I am on pace for a 66-second lap and two seconds ahead of my target pace.

What is the fix?

Get a pacing partner!

I don't have one, though. What do the pros use?

A $20,000 track lighting system!

PaceLights is designed to fix that problem by providing an alternative to expensive track pacing equipment.

This project is a follow-up to [PaceBot](https://github.com/maxmocarski/PaceBot). However, instead of following a moving RC car, which is sort of expensive and finicky, I am putting a light every 25 meters around a 400-meter track, simplifying production and lowering the cost.

### Example

For a 4:40 1600m (70 seconds per lap), this is how it would play out.

After you press start on the controller, you have five seconds to get to the line. The first light flashes green for 0.45 seconds as the target pace reaches it. For each 70-second lap, the next light comes on every 4.375 seconds. If it flashes before you reach the light, you're behind pace and need to speed up.

Just like the expensive version of these lights, they tell you where you have to be, not where you are. Not yet, at least.

## Hardware

I designed the enclosures in FreeCAD and the circuit boards in KiCad.

The [BOM](BOM.csv) comes out to around $140 total.

The controller has a 3.5-inch display, a start/stop button and a rotary encoder to keep things simple. For power, I am using a rechargeable battery.

The nodes each have 15 LEDs, a ping-pong ball diffuser and an ESP32-C3 to communicate with the controller. For power, I am using three AA batteries per node, which is a lot, but each has an off switch, so it will be more of a one-time thing and less of a "somehow charge 16 batteries at once" thing.

**Controller design files:** [Schematic](Hardware/Controller/Schematic.pdf), [Gerbers](Hardware/Controller/PaceLightsController-Gerbers.zip)

**Node design files:** [Schematic](Hardware/Node/Schematic.pdf), [Gerbers](Hardware/Node/PaceLights-Node-Gerbers.zip)

## Firmware

There are two parts, the nodes and the controller. The controller broadcasts the workout and elapsed time over ESP-NOW every 100 ms. Each node uses its own clock between updates and calculates its flash time based on its distance along the track.

I used this formula to show how it works.

```
Light activation time = Distance from start × Lap time / Track length
```

The track length is almost always 400m outdoors, but an indoor track might differ.

For example, a light at the 150m mark flashes 26.25 seconds into each 70-second lap. You can space the lights unevenly as long as you measure and enter each position correctly. If a node goes three seconds without receiving an update, it turns off.

The timing code handles the countdown, lap repeats and flash duration. Both programs use the same radio packet format, so any changes to that format must be made to both.

## How It Can Be Deployed

### 1. Configure the firmware

Edit these lines in Controller.ino.

```
uint32_t lapTime = 70000;     // milliseconds per lap
uint32_t trackLength = 40000; // centimeters
uint32_t laps = 4;
```

These are the parameters for your workout.

For example, for a 6:00 2000m on a 400m track, you would change lapTime to 72000, as that is 72 seconds per lap. Set trackLength to 40000, as the track is 400m, and set laps to 5, as 2000m is five laps on this track.

If you are doing your workout outside of lane one and running more than one lap, remember to change the track length to account for the additional distance.

Flash Controller.ino onto your controller's ESP32.

Then assign each node a distance by changing the following line in Node.ino to that node's respective distance.

```
constexpr uint32_t positionCM = 2500; // second light, 25m from the start
```

For 16 lights, you will start at 0 and add 2500 (25m) for each subsequent node.

### 2. Set up the lights on the track

It took some thought to figure out how to do this without a measuring tape. Here are the steps I came up with.

1. Pick a start line and a lane.
2. Put the first node beside the start line on the leftmost side of your lane.
3. Go to the 100m, 200m and 300m marks and place a node beside the left line of your lane at each mark.
4. Find the halfway point between your nodes by either eyeballing it or, if you have time, counting your steps heel to toe. Divide that number by two and take that many steps to find the positions for the 50m, 150m, 250m and 350m nodes.
5. Repeat step four, except this time use half the number of steps between the 0m and 50m nodes to find where to put the 25m, 75m, 125m, 175m, 225m, 275m, 325m and 375m nodes.
6. Run one practice lap at a slower, consistent pace. Time when you reach each node, compare it to when the light should come on and adjust the positioning accordingly.

### 3. Start your workout

Press the start button and do your workout!

## How to Contribute

I would like to know exactly how far away you can actually put a node from the controller. It's something I am still unsure about.

Also, the controller currently has a display that doesn't really get used!

1. **Report a bug or suggest a fix** by submitting an issue on [GitHub Issues](https://github.com/maxmocarski/PaceLights/issues).
2. **Change or improve the firmware** by forking the repository and opening a [pull request](https://github.com/maxmocarski/PaceLights/pulls). Just give an overview of what you changed. If you change Radio.h, make sure you change it in both the controller and node folders.
3. **Make the hardware better.** If you have a better idea for the hardware, like a better node design because mine is pretty simple, you can also submit that through a pull request. Just include a screenshot along with the editable KiCad or FreeCAD files.
4. **All three of the above** can also be done by simply DMing me on Slack at @maxmocarski1.

## Tech Stack

- FreeCAD – Enclosure design and 3D modeling
- KiCad – PCB design and schematics
- VS Code – Firmware development
- C++ – Programming language
- Arduino framework – ESP32 development
- ESP-NOW – Wireless communication
- Adafruit NeoPixel – LED control

## Dependencies

- [Arduino IDE](https://www.arduino.cc/en/software/)
- [Arduino ESP32 Core](https://github.com/espressif/arduino-esp32)
- [Adafruit NeoPixel](https://github.com/adafruit/Adafruit_NeoPixel)

Install the ESP32 board package through Boards Manager and Adafruit NeoPixel through Library Manager. Use ESP32 core 3.x.

## Screenshots!

![PaceLights screenshot 1](<screenshots/Screenshot 2026-12-30 165553.png>)

![PaceLights screenshot 2](<screenshots/Screenshot 2026-12-30 165724.png>)

![PaceLights screenshot 3](<screenshots/Screenshot 2026-12-31 195651.png>)

![PaceLights screenshot 4](<screenshots/Screenshot 2027-01-01 235320.png>)


## AI Disclosure

I used AI to assist with troubleshooting and firmware development, and spelling/grammar checks.


