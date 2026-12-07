# Digital Hairclip | V1
This baby project is a sort of exploratory process I went through to teach myself wiring + hardware as I began stepping into my larger CGM project. That being said, this hairclip only begged for really simple wire joints whilst also covering lots of different skills for you to practice, which is why I think this is a great project to reference if you're also just getting started! Using it is simple -- clip it onto your hair, and switch it on every once in a while (its powered by a 300mah LiPo battery, so be conservative with how you're using it!).

# Repository contents
Path	Description
firmware/bunny_clip/bunny_clip.ino	Main clip firmware. Loops the bunny animation on the T-Display S3 using TFT_eSPI with a sprite buffer.
firmware/bunny_clip/frames.h	Animation frames as 1-bit C arrays (53x20 px, 3 frames, 300 ms per frame), drawn at 6x scale.
art/pixil-gif-drawing_3.gif	Original 75x25 bunny animation, drawn in Pixilart.
bom.csv	Bill of materials, with a link and ownership status for each item.

There are no custom CAD parts and no custom PCB. The clip uses off-the-shelf boards mounted on off-the-shelf hair clips, with the electronics left exposed. The wiring is point-to-point (see below).

# Hardware

<i>Main clip</i>
LilyGO T-Display S3 (LCD version, 320x170)
300 mAh LiPo (LP402535), wired to a JST-PH plug
Inline push-button switch cable, joined to the board's battery cable
Alligator hair clip

<i>Charging</i>
The T-Display S3's onboard charger is too fast for a 300 mAh cell (about 580 mA), so the battery is charged off-board.
Charger: SparkFun USB LiPoly charger, modified to 100 mA.
Unplug the battery from the board before charging.

# Wiring
Solder the battery leads to a JST-PH plug. Check polarity against the board's connector before plugging in.
Join the switch cable to the board's battery cable so the switch sits in line with the battery.
Insulate the joints (Kapton tape or electrical tape) and secure the battery and board to the clip.

# Software setup
- Arduino IDE
- Board package: esp32 by Espressif Systems
  - Board: ESP32S3 Dev Module, with the settings from LilyGO's T-Display S3
- Libraries:
  - TFT_eSPI and its dependencies (OneButton, etc.): use the lib folder from LilyGO's T-Display S3 repository, copied into your Arduino libraries folder. Do not install TFT_eSPI from the Library   Manager, since that version isn't configured for this board.
  - Adafruit NeoPixel (matrix clip)

# Uploading

<i>Main clip</i>
Open firmware/bunny_clip/bunny_clip.ino. Keep frames.h in the same folder.
Select the board and port, then click Upload.
If the upload fails or the port disappears, hold BOOT, tap RST, release BOOT, and upload again.

<i>Changing the animation</i>
Draw the animation in Pixilart and export it as a GIF.
Convert the frames to a 1-bit C array and save them as frames.h.
Adjust S (the scale factor) in bunny_clip.ino so the animation fits on the 320x170 screen.

# Bill of materials
See bom.csv. Each item lists its quantity, whether it was already owned, and a link.

# Final Look [V1, V2]
<img width="631" height="763" alt="Screenshot 2026-12-07 at 6 55 49 PM" src="https://github.com/user-attachments/assets/d4d7c2fc-dd78-4998-9f44-c3abbd26a5cc" />
<img width="631" height="766" alt="Screenshot 2026-12-07 at 6 56 09 PM" src="https://github.com/user-attachments/assets/084e9631-6b52-4f8e-8115-44018f6713c4" />


