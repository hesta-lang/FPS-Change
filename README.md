# FPS Unlocker

A Geode mod for Geometry Dash on Android that changes Cocos2d's requested frame interval.

## Features

- Enable or disable the custom frame-rate target.
- Configure a target from 60 to 1000 FPS in Geode mod settings.
- Android 32-bit and 64-bit builds through GitHub Actions.

## Important limitations

This changes the game's requested frame interval; it does not increase the display's physical refresh rate or guarantee that the device can render at the selected rate. The actual FPS is limited by the screen refresh rate, Android scheduling, GPU/CPU performance, and the game itself.

This mod does not change Geometry Dash's physics tick rate or simulate extra physics steps. A higher render rate is not a guarantee of more accurate physics or better input latency.

## Build

Open Actions → Build FPS Unlocker and run the workflow, or push a commit to main. Download the FPS-Unlocker-Android artifact from the completed workflow run and install the .geode package through Geode.
