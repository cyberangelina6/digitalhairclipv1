// Bunny hairclip animation — LilyGO T-Display S3 (LCD, 320x170)
// Needs the TFT_eSPI library from LilyGO's T-Display-S3 repo (lib folder),
// which is already set up for this board's screen.

#include <TFT_eSPI.h>
#include "frames.h"

#define PIN_POWER_ON 15   // keeps the screen powered when running on battery
#define PIN_LCD_BL   38   // backlight

TFT_eSPI tft = TFT_eSPI();
TFT_eSprite spr = TFT_eSprite(&tft);   // off-screen buffer = no flicker

const int S  = 6;                          // 53x20 cropped art -> 318x120 on screen
const int OX = (320 - ANIM_W * S) / 2;     // 1
const int OY = (170 - ANIM_H * S) / 2;     // 25

// --- Colours: swap these two to flip the look ---
uint16_t BG, FG;

int frame = 0;

void setup() {
  pinMode(PIN_POWER_ON, OUTPUT);
  digitalWrite(PIN_POWER_ON, HIGH);
  pinMode(PIN_LCD_BL, OUTPUT);
  digitalWrite(PIN_LCD_BL, HIGH);

  tft.init();
  tft.setRotation(1);                       // landscape, 320 wide

  BG = tft.color565(255, 168, 246);         // pink 
  FG = TFT_BLACK;                           // bunnies

  tft.fillScreen(BG);                       // fills the borders once
  spr.createSprite(ANIM_W * S, ANIM_H * S);
}

void drawFrame(int f) {
  spr.fillSprite(BG);
  for (int y = 0; y < ANIM_H; y++)
    for (int x = 0; x < ANIM_W; x++)
      if (animFrames[f][y * ANIM_BYTES_PER_ROW + x / 8] & (0x80 >> (x % 8)))
        spr.fillRect(x * S, y * S, S, S, FG);
  spr.pushSprite(OX, OY);                   // sends the whole frame at once
}

void loop() {
  drawFrame(frame);
  frame = (frame + 1) % ANIM_FRAMES;
  delay(ANIM_FRAME_MS);
}
