Pops occurs when PCM5102a recalibrate.

How to fix:
- on suspend: keep the clock always on (need designxare-i2s modification...)
- on rate change (44 to 48 for example) : use SD feature of the dac, but does not work as intended (keeps poping as the sd is too soon)

check max98357a driver

check https://github.com/raspberrypi/linux/issues/2212

