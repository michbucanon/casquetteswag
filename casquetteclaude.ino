/*
 * FastLED 16-LED Ring Controller
 * Based on atuline's notamesh demo patterns
 * Adapted for circular LED ring topology
 */

#include <FastLED.h>

// LED Ring Configuration
#define DATA_PIN 4
#define NUM_LEDS 16
#define LED_TYPE WS2812
#define COLOR_ORDER RGB
#define BRIGHTNESS 96
#define FRAMES_PER_SECOND 120

CRGB leds[NUM_LEDS];

// Demo mode configuration
#define DEMO_MODE 1                    // 1 = demo mode enabled, 0 = single pattern
#define DEMO_DURATION 23               // Seconds per pattern in demo mode

// Global pattern variables
uint8_t gCurrentPatternNumber = 0;
uint8_t gHue = 0;
uint8_t max_bright = BRIGHTNESS;

// Palette management
CRGBPalette16 currentPalette;
CRGBPalette16 targetPalette;
TBlendType currentBlending = LINEARBLEND;
uint8_t currentPaletteNumber = 0;

// Pattern-specific variables
uint8_t thisdir = 0;
uint8_t thisrot = 1;
uint8_t allfreq = 16;
uint8_t thisspeed = 4;
uint8_t thishue = 0;
uint8_t thissat = 255;
uint8_t thisbri = 255;
uint8_t thisfade = 8;
int thisinc = 1;
uint8_t huediff = 64;

// Ripple variables
uint8_t color;
uint8_t centre = 0;
uint8_t step = -1;
uint8_t maxsteps = 8;
uint8_t bgcol = 0;
uint8_t bgbri = 0;

// ===== GRADIENT PALETTE DEFINITIONS =====

DEFINE_GRADIENT_PALETTE( rgi_15_gp ) {
  0,   4,  1, 31,
  31,  55,  1, 16,
  63, 197,  3,  7,
  95,  59,  2, 17,
  127,   6,  2, 34,
  159,  39,  6, 33,
  191, 112, 13, 32,
  223,  56,  9, 35,
  255,  22,  6, 38
};

DEFINE_GRADIENT_PALETTE( Analogous_1_gp ) {
  0,   3,  0, 255,
  63,  23,  0, 255,
  127,  67,  0, 255,
  191, 142,  0, 45,
  255, 255,  0,  0
};

DEFINE_GRADIENT_PALETTE( es_ocean_breeze_036_gp ) {
  0,   1,  6,  7,
  89,   1, 99, 111,
  153, 144, 209, 255,
  255,   0, 73, 82
};

DEFINE_GRADIENT_PALETTE( departure_gp ) {
  0,   8,  3,  0,
  42,  23,  7,  0,
  63,  75, 38,  6,
  84, 169, 99, 38,
  106, 213, 169, 119,
  116, 255, 255, 255,
  138, 135, 255, 138,
  148,  22, 255, 24,
  170,   0, 255,  0,
  191,   0, 136,  0,
  212,   0, 55,  0,
  255,   0, 55,  0
};

DEFINE_GRADIENT_PALETTE( es_landscape_64_gp ) {
  0,   0,  0,  0,
  37,   2, 25,  1,
  76,  15, 115,  5,
  127,  79, 213,  1,
  128, 126, 211, 47,
  130, 188, 209, 247,
  153, 144, 182, 205,
  204,  59, 117, 250,
  255,   1, 37, 192
};

DEFINE_GRADIENT_PALETTE( rainbowsherbet_gp ) {
  0, 255, 33,  4,
  43, 255, 68, 25,
  86, 255,  7, 25,
  127, 255, 82, 103,
  170, 255, 255, 242,
  209,  42, 255, 22,
  255,  87, 255, 65
};

DEFINE_GRADIENT_PALETTE( gr65_hult_gp ) {
  0, 247, 176, 247,
  48, 255, 136, 255,
  89, 220, 29, 226,
  160,   7, 82, 178,
  216,   1, 124, 109,
  255,   1, 124, 109
};

DEFINE_GRADIENT_PALETTE( gr64_hult_gp ) {
  0,   1, 124, 109,
  66,   1, 93, 79,
  104,  52, 65,  1,
  130, 115, 127,  1,
  150,  52, 65,  1,
  201,   1, 86, 72,
  239,   0, 55, 45,
  255,   0, 55, 45
};

DEFINE_GRADIENT_PALETTE( GMT_drywet_gp ) {
  0,  47, 30,  2,
  42, 213, 147, 24,
  84, 103, 219, 52,
  127,   3, 219, 207,
  170,   1, 48, 214,
  212,   1,  1, 111,
  255,   1,  7, 33
};

DEFINE_GRADIENT_PALETTE( ib15_gp ) {
  0, 113, 91, 147,
  72, 157, 88, 78,
  89, 208, 85, 33,
  107, 255, 29, 11,
  141, 137, 31, 39,
  255,  59, 33, 89
};

DEFINE_GRADIENT_PALETTE( lava_gp ) {
  0,   0,  0,  0,
  46,  18,  0,  0,
  96, 113,  0,  0,
  108, 142,  3,  1,
  119, 175, 17,  1,
  146, 213, 44,  2,
  174, 255, 82,  4,
  188, 255, 115,  4,
  202, 255, 156,  4,
  218, 255, 203,  4,
  234, 255, 255,  4,
  244, 255, 255, 71,
  255, 255, 255, 255
};

DEFINE_GRADIENT_PALETTE( Colorfull_gp ) {
  0,  10, 85,  5,
  25,  29, 109, 18,
  60,  59, 138, 42,
  93,  83, 99, 52,
  106, 110, 66, 64,
  109, 123, 49, 65,
  113, 139, 35, 66,
  116, 192, 117, 98,
  124, 255, 255, 137,
  168, 100, 180, 155,
  255,  22, 121, 174
};

DEFINE_GRADIENT_PALETTE( Pink_Purple_gp ) {
  0,  19,  2, 39,
  25,  26,  4, 45,
  51,  33,  6, 52,
  76,  68, 62, 125,
  102, 118, 187, 240,
  109, 163, 215, 247,
  114, 217, 244, 255,
  122, 159, 149, 221,
  149, 113, 78, 188,
  183, 128, 57, 155,
  255, 146, 40, 123
};

DEFINE_GRADIENT_PALETTE( Sunset_Real_gp ) {
  0, 120,  0,  0,
  22, 179, 22,  0,
  51, 255, 104,  0,
  85, 167, 22, 18,
  135, 100,  0, 103,
  198,  16,  0, 130,
  255,   0,  0, 160
};

DEFINE_GRADIENT_PALETTE( BlacK_Blue_Magenta_White_gp ) {
  0,   0,  0,  0,
  42,   0,  0, 45,
  84,   0,  0, 255,
  127,  42,  0, 255,
  170, 255,  0, 255,
  212, 255, 55, 255,
  255, 255, 255, 255
};

DEFINE_GRADIENT_PALETTE( BlacK_Magenta_Red_gp ) {
  0,   0,  0,  0,
  63,  42,  0, 45,
  127, 255,  0, 255,
  191, 255,  0, 45,
  255, 255,  0,  0
};

DEFINE_GRADIENT_PALETTE( BlacK_Red_Magenta_Yellow_gp ) {
  0,   0,  0,  0,
  42,  42,  0,  0,
  84, 255,  0,  0,
  127, 255,  0, 45,
  170, 255,  0, 255,
  212, 255, 55, 45,
  255, 255, 255,  0
};

DEFINE_GRADIENT_PALETTE( Blue_Cyan_Yellow_gp ) {
  0,   0,  0, 255,
  63,   0, 55, 255,
  127,   0, 255, 255,
  191,  42, 255, 45,
  255, 255, 255,  0
};



void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println(F("FastLED 16-LED Ring Controller"));
  Serial.println(F("Based on atuline's notamesh patterns"));
  Serial.print(F("Number of LEDs: ")); Serial.println(NUM_LEDS);
  Serial.print(F("Demo mode: ")); Serial.println(DEMO_MODE ? "ENABLED" : "DISABLED");
  Serial.print(F("Pattern duration: ")); Serial.print(DEMO_DURATION); Serial.println(F(" seconds"));
  
  FastLED.addLeds<LED_TYPE, DATA_PIN, COLOR_ORDER>(leds, NUM_LEDS).setCorrection(TypicalLEDStrip);
  FastLED.setBrightness(BRIGHTNESS);
  FastLED.setMaxPowerInVoltsAndMilliamps(5, 500);
  
  // Load first palette
  currentPalette = rgi_15_gp;
  targetPalette = rgi_15_gp;
  
  Serial.println(F("Setup complete!"));
  Serial.print(F("Total palettes: ")); Serial.println(18);
  Serial.println(F("---"));
}

// Pattern function list
typedef void (*SimplePatternList[])();
SimplePatternList gPatterns = {
  rainbow_march,
  confetti_ring, 
  juggle_ring,
  one_sin_ring,
  plasma_ring,
  noise8_ring,
  ripple_ring,
  serendipitous_ring,
  fadein_ring,
  two_sin_ring,
  three_sin_ring,
  matrix_saw_ring,
  one_sine_phase_ring,
  two_sin_phase_ring
};

const char* patternNames[] = {
  "Rainbow March",
  "Confetti",
  "Juggle",
  "One Sine",
  "Plasma",
  "Noise8",
  "Ripple",
  "Serendipitous",
  "Fade In",
  "Two Sine",
  "Three Sine",
  "Matrix Saw",
  "One Sine Phase",
  "Two Sine Phase"
};

#define ARRAY_SIZE(A) (sizeof(A) / sizeof((A)[0]))

void loop() {
  // Call current pattern
  gPatterns[gCurrentPatternNumber]();
  
  FastLED.show();
  FastLED.delay(1000 / FRAMES_PER_SECOND);
  
  // Periodic updates
  EVERY_N_MILLISECONDS(20) { gHue++; }
  
  // Demo mode - auto pattern change
  if(DEMO_MODE) {
    EVERY_N_SECONDS(DEMO_DURATION) { 
      nextPattern(); 
    }
  }
  
  // Palette blending
  EVERY_N_MILLISECONDS(100) {
    uint8_t maxChanges = 24;
    nblendPaletteTowardPalette(currentPalette, targetPalette, maxChanges);
  }
  
  // Change target palette periodically
  EVERY_N_SECONDS(17) {
    currentPaletteNumber = (currentPaletteNumber + 1) % 18;
    
    // Switch to next palette
    switch(currentPaletteNumber) {
      case 0: targetPalette = rgi_15_gp; break;
      case 1: targetPalette = Analogous_1_gp; break;
      case 2: targetPalette = es_ocean_breeze_036_gp; break;
      case 3: targetPalette = departure_gp; break;
      case 4: targetPalette = es_landscape_64_gp; break;
      case 5: targetPalette = rainbowsherbet_gp; break;
      case 6: targetPalette = gr65_hult_gp; break;
      case 7: targetPalette = gr64_hult_gp; break;
      case 8: targetPalette = GMT_drywet_gp; break;
      case 9: targetPalette = ib15_gp; break;
      case 10: targetPalette = lava_gp; break;
      case 11: targetPalette = Colorfull_gp; break;
      case 12: targetPalette = Pink_Purple_gp; break;
      case 13: targetPalette = Sunset_Real_gp; break;
      case 14: targetPalette = BlacK_Blue_Magenta_White_gp; break;
      case 15: targetPalette = BlacK_Magenta_Red_gp; break;
      case 16: targetPalette = BlacK_Red_Magenta_Yellow_gp; break;
      case 17: targetPalette = Blue_Cyan_Yellow_gp; break;
    }
    
    Serial.print(F("Switching to palette #"));
    Serial.println(currentPaletteNumber);
  }
  
/*  // FPS debug info
  EVERY_N_SECONDS(5) {
    Serial.print(F("FPS: ")); Serial.println(FastLED.getFPS());
  }*/
}

void nextPattern() {
  gCurrentPatternNumber = (gCurrentPatternNumber + 1) % ARRAY_SIZE(gPatterns);
  Serial.print(F("Switching to pattern #"));
  Serial.print(gCurrentPatternNumber);
  Serial.print(F(": "));
  Serial.println(patternNames[gCurrentPatternNumber]);
}

// ===== PATTERN IMPLEMENTATIONS =====

// Pattern 0: Rainbow March
void rainbow_march() {
  static uint8_t thisbeat = 0;
  thisbeat = beatsin8(thisspeed, 0, 255);
  
  for(int i = 0; i < NUM_LEDS; i++) {
    uint8_t index = (thisbeat + i * (256 / NUM_LEDS)) & 255;
    leds[i] = ColorFromPalette(currentPalette, index, thisbri, currentBlending);
  }
}

// Pattern 1: Confetti
void confetti_ring() {
  fadeToBlackBy(leds, NUM_LEDS, thisfade);
  int pos = random16(NUM_LEDS);
  leds[pos] += CHSV((thishue + random16(huediff)) / 4, thissat, thisbri);
  thishue = thishue + thisinc;
}

// Pattern 2: Juggle
void juggle_ring() {
  fadeToBlackBy(leds, NUM_LEDS, 20);
  uint8_t dothue = 0;
  for(int i = 0; i < 4; i++) {
    int pos = beatsin16(i + 7, 0, NUM_LEDS - 1);
    leds[pos] |= CHSV(dothue, 200, 255);
    dothue += 32;
  }
}

// Pattern 3: One Sine
void one_sin_ring() {
  static uint8_t thisphase = 0;
  
  EVERY_N_MILLISECONDS(20) {
    thisphase += beatsin8(6, -4, 4);
    
    for(int i = 0; i < NUM_LEDS; i++) {
      uint8_t colorIndex = cubicwave8((i * 256 / NUM_LEDS) + thisphase);
      leds[i] = ColorFromPalette(currentPalette, colorIndex, thisbri, currentBlending);
    }
  }
}

// Pattern 4: Plasma
void plasma_ring() {
  static uint8_t thisPhase = 0;
  static uint8_t thatPhase = 0;
  
  EVERY_N_MILLISECONDS(20) {
    thisPhase += beatsin8(6, -4, 4);
    thatPhase += beatsin8(7, -4, 4);
    
    for(int i = 0; i < NUM_LEDS; i++) {
      uint8_t colorIndex = cubicwave8((i * 23) + thisPhase) / 2 + 
                           cos8((i * 15) + thatPhase) / 2;
      leds[i] = ColorFromPalette(currentPalette, colorIndex, thisbri, LINEARBLEND);
    }
  }
}

// Pattern 5: Noise8
void noise8_ring() {
  static uint16_t xscale = 30;
  static uint16_t yscale = 30;
  
  for(int i = 0; i < NUM_LEDS; i++) {
    uint8_t index = inoise8(i * xscale, millis() / 10 * yscale);
    leds[i] = ColorFromPalette(currentPalette, index, thisbri, LINEARBLEND);
  }
}

// Pattern 6: Ripple
void ripple_ring() {
  static uint8_t localStep = 0;
  static uint8_t localCentre = 0;
  static uint8_t localColor = 0;
  static unsigned long lastUpdate = 0;
  
  if(millis() - lastUpdate > 50) {
    lastUpdate = millis();
    
    fadeToBlackBy(leds, NUM_LEDS, 64);
    
    if(localStep == 0) {
      localCentre = random8(NUM_LEDS);
      localColor = random8();
      leds[localCentre] = CHSV(localColor, 255, 255);
      localStep = 1;
    } else if(localStep < maxsteps) {
      leds[localCentre] = CHSV(localColor, 255, 255);
      
      for(int i = 1; i <= localStep; i++) {
        int left = (localCentre - i + NUM_LEDS) % NUM_LEDS;
        int right = (localCentre + i) % NUM_LEDS;
        uint8_t brightness = 255 - (i * 255 / maxsteps);
        leds[left] = CHSV(localColor, 255, brightness);
        leds[right] = CHSV(localColor, 255, brightness);
      }
      localStep++;
    } else {
      localStep = 0;
    }
  }
}

// Pattern 7: Serendipitous
void serendipitous_ring() {
  static uint8_t thisdir = 0;
  static uint8_t thisrot = 0;
  
  EVERY_N_MILLISECONDS(5) {
    uint8_t tmpdir = sin8(millis() / 200);
    uint8_t tmprot = sin8(millis() / 200 + 64);
    
    if(thisdir != tmpdir || thisrot != tmprot) {
      thisdir = tmpdir;
      thisrot = tmprot;
      
      for(int i = 0; i < NUM_LEDS; i++) {
        uint8_t tmpval = sin8((i * allfreq + thisrot) / 2);
        leds[i] = CHSV(tmpval, thissat, tmpval);
      }
    }
  }
}

// Pattern 8: Fade In
void fadein_ring() {
  static uint8_t thisinc = 1;
  static uint8_t thiscol = 0;
  static uint8_t thisdir = 0;
  
  EVERY_N_MILLISECONDS(20) {
    uint8_t tmpdir = sin8(millis() / 500);
    uint8_t tmpinc = beatsin8(10, 1, 6);
    
    if(tmpdir != thisdir) {
      thisdir = tmpdir;
      thiscol = 0;
    }
    
    if(tmpinc != thisinc) {
      thisinc = tmpinc;
      thiscol = 0;
    }
    
    for(int i = 0; i < NUM_LEDS; i++) {
      int tmpval = sin8((i * allfreq + thiscol) / 2);
      leds[i] = CHSV(tmpval, thissat, tmpval);
    }
    
    thiscol += thisinc;
  }
}

// Pattern 9: Two Sine
void two_sin_ring() {
  static uint8_t thisPhase = 0;
  static uint8_t thatPhase = 0;
  
  EVERY_N_MILLISECONDS(20) {
    thisPhase += beatsin8(6, -4, 4);
    thatPhase += beatsin8(7, -4, 4);
    
    for(int i = 0; i < NUM_LEDS; i++) {
      uint8_t colorIndex = sin8((i * 256 / NUM_LEDS) + thisPhase) / 2 + 
                           sin8((i * 256 / NUM_LEDS) + thatPhase) / 2;
      leds[i] = ColorFromPalette(currentPalette, colorIndex, thisbri, currentBlending);
    }
  }
}

// Pattern 10: Three Sine
void three_sin_ring() {
  static uint8_t phase1 = 0;
  static uint8_t phase2 = 0;
  static uint8_t phase3 = 0;
  
  EVERY_N_MILLISECONDS(20) {
    phase1 += beatsin8(6, -4, 4);
    phase2 += beatsin8(7, -4, 4);
    phase3 += beatsin8(8, -4, 4);
    
    for(int i = 0; i < NUM_LEDS; i++) {
      uint8_t colorIndex = (sin8((i * 256 / NUM_LEDS) + phase1) / 3) + 
                           (sin8((i * 256 / NUM_LEDS) + phase2) / 3) +
                           (sin8((i * 256 / NUM_LEDS) + phase3) / 3);
      leds[i] = ColorFromPalette(currentPalette, colorIndex, thisbri, currentBlending);
    }
  }
}

// Pattern 11: Matrix Saw
void matrix_saw_ring() {
  static uint8_t hue = 0;
  
  EVERY_N_MILLISECONDS(50) {
    hue++;
    int pos = beatsin16(13, 0, NUM_LEDS - 1);
    
    leds[pos] += CHSV(hue, 255, 192);
    
    for(int i = 0; i < NUM_LEDS; i++) {
      leds[i].nscale8(250);
    }
  }
}

// Pattern 12: One Sine with Phase
void one_sine_phase_ring() {
  static int thisphase = 0;
  
  EVERY_N_MILLISECONDS(20) {
    thisphase += beatsin8(6, -4, 4);
    
    for(int i = 0; i < NUM_LEDS; i++) {
      uint8_t colorIndex = cubicwave8((i * allfreq + thisphase) / 2);
      leds[i] = ColorFromPalette(currentPalette, colorIndex, thisbri, currentBlending);
    }
  }
}

// Pattern 13: Two Sine with Phase
void two_sin_phase_ring() {
  static int phase1 = 0;
  static int phase2 = 0;
  
  EVERY_N_MILLISECONDS(20) {
    phase1 += beatsin8(6, -4, 4);
    phase2 += beatsin8(7, -4, 4);
    
    for(int i = 0; i < NUM_LEDS; i++) {
      uint8_t colorIndex = cubicwave8((i * allfreq + phase1) / 2) / 2 + 
                           cubicwave8((i * allfreq + phase2) / 2) / 2;
      leds[i] = ColorFromPalette(currentPalette, colorIndex, thisbri, currentBlending);
    }
  }
}