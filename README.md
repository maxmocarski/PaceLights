What your project is and where it can be used
What you made it with
    A demo of your project (image or video works!)
    How other people can contribute to it
    How it can be deployed


# Pacelights

## Overview
If I want to run a 70 second lap and i come thorugh the first 200 meters in 33, I am on pace for a 66 second lap and 2 seconds under pace. 
What is the fix? 
Get a pacing partner! 
I dont have one though, what do the pros use? 
A 20,000 dollar track light system! 

Pacelights are made to fix that problem, they are a alternative to expensive track light pacing equipment. 
This project is a follow up for [Pacebot](https://github.com/maxmocarski/PaceBot). However instead of following a moving RC car, which is sort of expensive and finicky, I am putting a light every 25 meters around a 400 meter track, simlifying production and lowering the cost.

### Example
For a 4:40 1600m (70 sec/lap) this is how it would play out:
After you press start on the controler you have 10 seconds to get to the line, the first light flahsed green for .45 seconds, as the taget pace reaches it. For each 70sec lap, the next light comes on every 4.375 seconds. If it flashes before you reach the lgiht, you're behind pace and need to speed up. Just like the expnsive version of these lights, they tell you where you have to be not where you are, not yet at least.

## Hardware
I designed the enclosures in FreeCAD and the circuit boards in KiCad.

The [BOM]() comes out to around 120$ total.
The controller has a 3.5 inh display, start/stop button and a rotary encoder to keep it simple, for power I am using a rechargable battery.
The nodes each have 15 led lights, a pingpong ball diffused and an esp32-c3 to communicate with the controller, for power I am using 3 AA battries each, which is alot, but each has an off switch so it will be more of a one time thing and less of a charge 16 batteries at once somehow thing.

Design Files for controller: [Schematic](Hardware/Controller/Schematic.pdf), [Gerbers](Hardware/Controller/PaceLightsController-Gerbers.zip)
Design Files for nodes: [Schematic](Hardware/Node/Schematic.pdf), [Gerbers](Hardware/Node/PaceLights-Node-Gerbers.zip)



## Firmware
There are two parts, the Nodes and a controler. The controller broadcasts the workout and lesaped time over ESP-NOW every 100ms, each node uses its own clock between updates and calculates its flash time from its distance along the track. I created this formula to show this:

Light turn on time = distance from start × lap time / track length (almost always 400m but an indoor track might diifer)

For example, a light at the 150m mark flashed 26.25 seconds into each 70-second lap. You can space the lights unevely as long as you measured and entered each position correctly. If a node goes three seonds withour reciving an update, it turns off. 

The timing code handles the count down, lap repeats and the flash duration. Both codes use the same radio packet. So any changes must be done to both.

## How it can be Deployed.

1. Edit these lines on the controller.ino:
    ```
    uint32_t lapTime = 70000;    // milliseconds per lap
    uint32_t trackLength = 40000; // centimeters
    uint32_t laps = 4;
    ```

    these are what the parameters are for your workout. 
    ex; for a 5:00 2000m on a 400m track, you would change laptime to 75000 as its 75 sec per lap, set track length to 40000 as the track is 400m, and set the laps to 5, as 2000m is 5 laps on this track. If you are doing your workout not in lane one and oign more than one lap, remember to change the track length as it changes.
    flash the controller.ino onto your controllers esp32.

    Then have each enclosure have a distance, by changing this line to that nodes respective distance
 
    `constexpr uint32_t positionCM = 2500; // second light, 25 m from the start`

    for 16 lights you will start at 0 and add 2500 (25m) for each node.

2. Set up the lights on the track. It took some though to do this without having a measurning tape, here are the step I came up with
    1. Pick a start line, and a start lane.
    2. Put the first node on the start line left most side. 
    3. Go to the 100m, 200m and 300m marks and put the node on the left line for your lane.
    4. Find the halfway point between you nodes by either eyeballing it, or if you have time, count your steps, toe to toe, divide by 2 and then take that many steps out for the 50m,150m,250m and 350m nodes.
    5. Repeat step 4 except use amount of steps between node 0-50m/2 to find where to put nodes 25m,75m,125m,175m,225m,275m,325m and 375m.
    6. Run one practice lap at a slower pace and time when you hit each node what the light shoudl be doing, and ajust, if the light comes on too quick move it back to and vice versa. 

3. press the startbutton and do you workout!

## How to contribute
I would like to be able to know exactly how far away you can actaully put a node, its soemthign that I am unsure abotu still.
Also the right now the controller I have has a display but it dosent really get used! 
1. **You can report a bug or a fix** by submitting a issue on [github issues](https://github.com/maxmocarski/PaceLights/issues).
2. **Change or improve the firmware** by forking the repo and opening a [pull request](https://github.com/maxmocarski/PaceLights/pulls) Just give an overview of what you changed. And if you changed Raido.h make sure you change both the controller and node Radio.h.
3. **Make the harware better** If you have a better idea for the hardware, like a better node design because mine is simple, you can also do that through a pull request, just submit a screen shot, along with the editable kicad or freecad files.
4. **All of the previous three** can also be done by just DMing me on slack @maxmocarski1




