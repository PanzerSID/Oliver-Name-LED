

// Funktionsprototypen für neue Effekte
void renderTVGlow();
void renderBouncingBalls();
void renderFireworks1D();


#include <FastLED.h>

// ... alle globalen Variablen und Arrays ...


// Board: Elegoo/Arduino Nano (ATmega328)
// Buchstaben und LED-Anzahlen:
// O=9, L=6, I=5, V=8, E=9, R=10

#define LED_TYPE    WS2812B
#define COLOR_ORDER GRB
#define BRIGHTNESS  255

// Pins für die 6 Leisten
#define PIN_O 2
#define PIN_L 3
#define PIN_I 4
#define PIN_V 5
#define PIN_E 6
#define PIN_R 7

// Taster (gegen GND, interner Pullup)
#define BUTTON_PIN 8

// LED-Anzahlen
const uint16_t NUM_O = 9;
const uint16_t NUM_L = 6;
const uint16_t NUM_I = 5;
const uint16_t NUM_V = 8;
const uint16_t NUM_E = 9;
const uint16_t NUM_R = 10;
// Richtungsflags für jede Leiste (false = normal, true = umgekehrt)
const bool REV_O = false;
const bool REV_L = false;
const bool REV_I = false;
const bool REV_V = false;
const bool REV_E = false;
const bool REV_R = false;

// Effektanzahl und Timing-Konstanten
#define NUM_EFFECTS 25
#define EFFECT_DURATION_MS 60000UL
#define FADE_OUT_DURATION_MS 5000UL

// Paletten für Effekte
#include <FastLED.h>
CRGBPalette16 paletteOcean = OceanColors_p;
CRGBPalette16 paletteSunset = LavaColors_p; // Ersatz für Sunset_Real_gp

// Globale Steuerungsvariablen
uint16_t gTime = 0;
uint8_t currentEffect = 0;
bool effectsEnabled = true;
uint32_t effectStartMs = 0;
bool extendedMode = false;
uint32_t lastFrameMs = 0;
const uint32_t frameIntervalMs = 33; // ~30 FPS

// Button-Handling
uint8_t lastBtnState = HIGH;
uint32_t lastBtnChangeMs = 0;
const uint32_t debounceMs = 40;
uint8_t stableBtnState = HIGH;
uint32_t pressStartMs = 0;
bool holdConfirmed = false;

// CRGB-Arrays für jede Buchstabenleiste
CRGB ledsO[NUM_O];
CRGB ledsL[NUM_L];
CRGB ledsI[NUM_I];
CRGB ledsV[NUM_V];
CRGB ledsE[NUM_E];
CRGB ledsR[NUM_R];




uint8_t heatO[NUM_O];
uint8_t heatL[NUM_L];
uint8_t heatI[NUM_I];
uint8_t heatV[NUM_V];
uint8_t heatE[NUM_E];
uint8_t heatR[NUM_R];


// --- Neue Effekte ---
void renderTVGlow() {
  gTime++;
  for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=CHSV(160+random8(30),60+random8(80),80+random8(100));
  for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=CHSV(160+random8(30),60+random8(80),80+random8(100));
  for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=CHSV(160+random8(30),60+random8(80),80+random8(100));
  for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=CHSV(160+random8(30),60+random8(80),80+random8(100));
  for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=CHSV(160+random8(30),60+random8(80),80+random8(100));
  for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=CHSV(160+random8(30),60+random8(80),80+random8(100));
}

void renderBouncingBalls() {
  static float posO=0, velO=0.7, gravO=-0.03;
  static float posL=0, velL=0.6, gravL=-0.025;
  static float posI=0, velI=0.8, gravI=-0.035;
  static float posV=0, velV=0.5, gravV=-0.02;
  static float posE=0, velE=0.65, gravE=-0.028;
  static float posR=0, velR=0.75, gravR=-0.032;
  auto bounce=[&](float& pos, float& vel, float grav, uint16_t n, CRGB* arr, uint8_t hue) {
    for(uint16_t i=0;i<n;i++) arr[i].fadeToBlackBy(40);
    pos+=vel; vel+=grav;
    if(pos<0) { pos=0; vel=-vel*0.85; if(fabs(vel)<0.1) vel=0.7+random8(10)*0.01; }
    if(pos>n-1) pos=n-1;
    arr[(uint16_t)pos]=CHSV(hue,255,220);
  };
  bounce(posO,velO,gravO,NUM_O,ledsO,0);
  bounce(posL,velL,gravL,NUM_L,ledsL,32);
  bounce(posI,velI,gravI,NUM_I,ledsI,64);
  bounce(posV,velV,gravV,NUM_V,ledsV,96);
  bounce(posE,velE,gravE,NUM_E,ledsE,128);
  bounce(posR,velR,gravR,NUM_R,ledsR,160);
}

void renderFireworks1D() {
  static uint8_t state[6][20]={0};
  static uint8_t bright[6][20]={0};
  static uint8_t t=0; t++;
  auto fire=[&](uint16_t n, CRGB* arr, uint8_t hue, int l) {
    for(int i=0;i<n;i++) {
      if(state[l][i]==0 && random8()<2) { state[l][i]=1; bright[l][i]=255; }
      if(state[l][i]>0) {
        arr[i]=CHSV(hue,255,bright[l][i]);
        if(bright[l][i]>10) bright[l][i]-=random8(8,16); else { state[l][i]=0; bright[l][i]=0; }
      } else arr[i].fadeToBlackBy(30);
    }
  };
  fire(NUM_O,ledsO,0,0); fire(NUM_L,ledsL,32,1); fire(NUM_I,ledsI,64,2);
  fire(NUM_V,ledsV,96,3); fire(NUM_E,ledsE,128,4); fire(NUM_R,ledsR,160,5);
}

// Effektauswahl: wir schalten deterministisch durch 25 Effekte (0..24)

void setup() {
  FastLED.addLeds<LED_TYPE, PIN_O, COLOR_ORDER>(ledsO, NUM_O);
  FastLED.addLeds<LED_TYPE, PIN_L, COLOR_ORDER>(ledsL, NUM_L);
  FastLED.addLeds<LED_TYPE, PIN_I, COLOR_ORDER>(ledsI, NUM_I);
  FastLED.addLeds<LED_TYPE, PIN_V, COLOR_ORDER>(ledsV, NUM_V);
  FastLED.addLeds<LED_TYPE, PIN_E, COLOR_ORDER>(ledsE, NUM_E);
  FastLED.addLeds<LED_TYPE, PIN_R, COLOR_ORDER>(ledsR, NUM_R);

  FastLED.setBrightness(BRIGHTNESS);
  FastLED.clear(true);

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  // Zufallsquelle grob initialisieren
  random16_add_entropy((uint16_t)millis());

  // Initialzustände
  currentEffect = 0;
  effectsEnabled = true;
  effectStartMs = millis();

  // Init Fire-Heat Arrays
  memset(heatO, 0, sizeof(heatO));
  memset(heatL, 0, sizeof(heatL));
  memset(heatI, 0, sizeof(heatI));
  memset(heatV, 0, sizeof(heatV));
  memset(heatE, 0, sizeof(heatE));
  memset(heatR, 0, sizeof(heatR));
  // Start mit erstem Effekt (deterministischer Zyklus)
  currentEffect = 0;
  effectsEnabled = true;
  effectStartMs = millis();
}

void loop() {
  handleButton();

  // Auto-Off nach 30 s
  uint32_t nowMs = millis();
  uint32_t runMs = extendedMode ? (10UL * 60UL * 1000UL) : EFFECT_DURATION_MS; // 10 Minuten im Extended-Mode
  uint32_t duration = runMs + FADE_OUT_DURATION_MS;
  if (effectsEnabled && (nowMs - effectStartMs >= duration)) {
    effectsEnabled = false;
    extendedMode = false; // Nach 10 min zurück in normalen Modus
    allOff();
    FastLED.show();
  }

  // Effekte nur darstellen, wenn aktiv
  if (!effectsEnabled) {
    // Im Off-Zustand nichts tun (Button schaltet weiter)
    return;
  }

  uint32_t now = millis();
  if (now - lastFrameMs >= frameIntervalMs) {
    lastFrameMs = now;
    runEffect(currentEffect);
    // Globales Fade-In/Out (sanfte Übergänge, kein Flimmern)
    uint8_t env = envelopeLevel();
    applyEnvelope(env);
    FastLED.show();
  }
}

void handleButton() {
  uint8_t reading = digitalRead(BUTTON_PIN);
  if (reading != lastBtnState) {
    lastBtnState = reading;
    lastBtnChangeMs = millis();
  }
  if (millis() - lastBtnChangeMs > debounceMs) {
    if (reading != stableBtnState) {
      stableBtnState = reading;
      // Flanke: gedrückt (LOW) → Start Zeit merken, keine sofortige Aktion
      if (stableBtnState == LOW) {
        pressStartMs = millis();
        holdConfirmed = false;
      }
      // Flanke: losgelassen (HIGH) → Kurz- oder Langdruck auswerten
      else { // HIGH
        uint32_t pressDur = millis() - pressStartMs;
        if (!holdConfirmed && pressDur < 3000) {
          // Kurzdruck: zum nächsten Effekt (deterministischer Kreis)
          currentEffect = (currentEffect + 1) % NUM_EFFECTS;
          effectsEnabled = true;
          extendedMode = false;
          effectStartMs = millis();
        }
        // Bei Langdruck wurde bereits bestätigt und extendedMode aktiviert.
        holdConfirmed = false;
      }
    } else {
      // stabiler Zustand; wenn gedrückt und 3s überschritten, Langdruck erkennen
      if (stableBtnState == LOW && !holdConfirmed) {
        if (millis() - pressStartMs >= 3000) {
          holdConfirmed = true;
          extendedMode = true;
          effectsEnabled = true;
          effectStartMs = millis();
          confirmBlink();
        }
      }
    }
  }
}

// Vorwärtsdeklarationen der neuen Effekte (für den Switch-Dispatcher)
void newEffect01(); void newEffect02(); void newEffect03(); void newEffect04(); void newEffect05();
void newEffect06(); void newEffect07(); void newEffect08(); void newEffect09(); void newEffect10();
void newEffect11(); void newEffect12(); void newEffect13(); void newEffect14(); void newEffect15();
void newEffect16(); void newEffect17(); void newEffect18(); void newEffect19(); void newEffect20();
void newEffect21(); void newEffect22(); void newEffect23(); void newEffect24(); void newEffect25();
void newEffect26(); void newEffect27(); void newEffect28(); void newEffect29(); void newEffect30();

void runEffect(uint8_t e) {
  switch (e) {
    case 0:  newEffect01(); break;
    case 1:  newEffect02(); break;
    case 2:  newEffect03(); break;
    case 3:  newEffect04(); break;
    case 4:  newEffect05(); break;
    case 5:  newEffect06(); break;
    case 6:  newEffect07(); break;
    case 7:  newEffect08(); break;
    case 8:  newEffect09(); break;
    case 9:  newEffect10(); break;
    case 10: newEffect11(); break;
    case 11: newEffect12(); break;
    case 12: newEffect13(); break;
    case 13: newEffect14(); break;
    case 14: newEffect15(); break;
    case 15: newEffect16(); break;
    case 16: newEffect17(); break;
    case 17: newEffect18(); break;
    case 18: newEffect19(); break;
    case 19: newEffect20(); break;
    case 20: newEffect21(); break;
    case 21: newEffect22(); break;
    case 22: newEffect23(); break;
    case 23: newEffect24(); break;
    case 24: newEffect25(); break;
  }
}

// ========= Hilfsfunktionen =========

void allOff() {
  fill_solid(ledsO, NUM_O, CRGB::Black);
  fill_solid(ledsL, NUM_L, CRGB::Black);
  fill_solid(ledsI, NUM_I, CRGB::Black);
  fill_solid(ledsV, NUM_V, CRGB::Black);
  fill_solid(ledsE, NUM_E, CRGB::Black);
  fill_solid(ledsR, NUM_R, CRGB::Black);
}

uint16_t mapIndex(uint16_t i, uint16_t n, bool rev) { return rev ? (n - 1 - i) : i; }
// Keine Zufallsauswahl mehr nötig (deterministisches Durchschalten)


void fillRainbowLogical(CRGB* strip, uint16_t n, bool rev, uint8_t startHue, uint8_t delta) {
  for (uint16_t i = 0; i < n; i++) {
    uint8_t h = startHue + (uint8_t)(i * delta);
    strip[mapIndex(i, n, rev)] = CHSV(h, 255, BRIGHTNESS);
  }
}

void chaseStrip(CRGB* strip, uint16_t n, bool rev, uint8_t phase, CHSV onCol, CHSV offCol, uint8_t modulo) {
  for (uint16_t i = 0; i < n; i++) {
    uint16_t j = mapIndex(i, n, rev);
    strip[j] = (i % modulo == phase) ? onCol : offCol;
  }
}

void colorWipe(CRGB* strip, uint16_t n, bool rev, CHSV col, uint16_t step) {
  for (uint16_t i = 0; i < n; i++) {
    uint16_t j = mapIndex(i, n, rev);
    if (i <= step) {
      strip[j] = col;
    } else {
      strip[j] = CRGB::Black;
    }
  }
}

void waveBrightness(CRGB* strip, uint16_t n, bool rev, CHSV base, uint16_t t, uint8_t speed, uint8_t amp) {
  for (uint16_t i = 0; i < n; i++) {
    uint8_t b = (sin8((i * 16) + (t * speed)) * amp) / 255;
    strip[mapIndex(i, n, rev)] = CHSV(base.h, base.s, b);
  }
}

void gradientStrip(CRGB* strip, uint16_t n, bool rev, uint8_t hStart, uint8_t hEnd) {
  for (uint16_t i = 0; i < n; i++) {
    uint8_t h = lerp8by8(hStart, hEnd, (uint8_t)((i * 255) / (n - 1)));
    strip[mapIndex(i, n, rev)] = CHSV(h, 255, BRIGHTNESS);
  }
}

uint8_t envelopeLevel() {
  uint32_t elapsed = millis() - effectStartMs;
  uint32_t total = EFFECT_DURATION_MS + FADE_OUT_DURATION_MS;
  if (elapsed < EFFECT_DURATION_MS) {
    return 255; // Volle Helligkeit während der Leuchtdauer
  } else if (elapsed < total) {
    uint32_t fadeElapsed = elapsed - EFFECT_DURATION_MS;
    return (uint8_t)(255 - (fadeElapsed * 255UL / FADE_OUT_DURATION_MS)); // Langsames Ausblenden
  }
  return 0; // Komplett aus
}

void applyEnvelope(uint8_t lvl) {
  nscale8_video(ledsO, NUM_O, lvl);
  nscale8_video(ledsL, NUM_L, lvl);
  nscale8_video(ledsI, NUM_I, lvl);
  nscale8_video(ledsV, NUM_V, lvl);
  nscale8_video(ledsE, NUM_E, lvl);
  nscale8_video(ledsR, NUM_R, lvl);
}

void confirmBlink() {
  // Bestätigung: alle Buchstaben 2× rot blinken
  for (uint8_t n=0; n<2; n++) {
    fill_solid(ledsO, NUM_O, CRGB::Red);
    fill_solid(ledsL, NUM_L, CRGB::Red);
    fill_solid(ledsI, NUM_I, CRGB::Red);
    fill_solid(ledsV, NUM_V, CRGB::Red);
    fill_solid(ledsE, NUM_E, CRGB::Red);
    fill_solid(ledsR, NUM_R, CRGB::Red);
    FastLED.show();
    delay(120);
    allOff();
    FastLED.show();
    delay(120);
  }
}

void fireStep(uint8_t* heat, CRGB* strip, uint16_t n) {
  // Kühlung
  for (uint16_t i = 0; i < n; i++) heat[i] = qsub8(heat[i], random8(0, 4));
  // Wärme nach oben steigen lassen
  for (int i = n - 1; i >= 2; i--) heat[i] = (heat[i - 1] + heat[i - 2] + heat[i - 2]) / 3;
  // Zufällige Zündungen am Boden
  if (n > 0) heat[0] = qadd8(heat[0], random8(0, 64));
  if (n > 1) heat[1] = qadd8(heat[1], random8(0, 64));
  // In Farben umsetzen
  for (uint16_t i = 0; i < n; i++) strip[i] = HeatColor(heat[i]);
}

// ========= Effekte =========

// 0: Einfarbig pro Buchstabe
#if 0 // Alte Effekt-Implementierungen deaktivieren, um Sketchgröße zu reduzieren
void effectSolidColors() {
  static uint16_t t = 0; t++;
  for (uint16_t i = 0; i < NUM_O; i++) ledsO[mapIndex(i, NUM_O, REV_O)] = CHSV((t + i * 10) % 255, 255, sin8(t + i * 5));
  for (uint16_t i = 0; i < NUM_L; i++) ledsL[mapIndex(i, NUM_L, REV_L)] = CHSV((t + i * 10 + 32) % 255, 255, sin8(t + i * 5));
  for (uint16_t i = 0; i < NUM_I; i++) ledsI[mapIndex(i, NUM_I, REV_I)] = CHSV((t + i * 10 + 64) % 255, 255, sin8(t + i * 5));
  for (uint16_t i = 0; i < NUM_V; i++) ledsV[mapIndex(i, NUM_V, REV_V)] = CHSV((t + i * 10 + 96) % 255, 255, sin8(t + i * 5));
  for (uint16_t i = 0; i < NUM_E; i++) ledsE[mapIndex(i, NUM_E, REV_E)] = CHSV((t + i * 10 + 128) % 255, 255, sin8(t + i * 5));
  for (uint16_t i = 0; i < NUM_R; i++) ledsR[mapIndex(i, NUM_R, REV_R)] = CHSV((t + i * 10 + 160) % 255, 255, sin8(t + i * 5));
}

// 1: Rainbow pro Leiste mit Offsets
void effectRainbowFlow() {
  baseHue++;
  fillRainbowLogical(ledsO, NUM_O, REV_O, baseHue, 7);
  fillRainbowLogical(ledsL, NUM_L, REV_L, baseHue + 16, 7);
  fillRainbowLogical(ledsI, NUM_I, REV_I, baseHue + 32, 7);
  fillRainbowLogical(ledsV, NUM_V, REV_V, baseHue + 48, 7);
  fillRainbowLogical(ledsE, NUM_E, REV_E, baseHue + 64, 7);
  fillRainbowLogical(ledsR, NUM_R, REV_R, baseHue + 80, 7);
}

// 2: Theater-Chase
void effectComet() {
  static uint16_t head = 0;
  static uint8_t fadeAmt = 32;
  for (uint16_t i = 0; i < NUM_O; i++) ledsO[i].fadeToBlackBy(fadeAmt);
  for (uint16_t i = 0; i < NUM_L; i++) ledsL[i].fadeToBlackBy(fadeAmt);
  for (uint16_t i = 0; i < NUM_I; i++) ledsI[i].fadeToBlackBy(fadeAmt);
  for (uint16_t i = 0; i < NUM_V; i++) ledsV[i].fadeToBlackBy(fadeAmt);
  for (uint16_t i = 0; i < NUM_E; i++) ledsE[i].fadeToBlackBy(fadeAmt);
  for (uint16_t i = 0; i < NUM_R; i++) ledsR[i].fadeToBlackBy(fadeAmt);

  ledsO[mapIndex(head % NUM_O, NUM_O, REV_O)] = CHSV((head * 5) % 255, 255, BRIGHTNESS);
  ledsL[mapIndex(head % NUM_L, NUM_L, REV_L)] = CHSV((head * 5 + 32) % 255, 255, BRIGHTNESS);
  ledsI[mapIndex(head % NUM_I, NUM_I, REV_I)] = CHSV((head * 5 + 64) % 255, 255, BRIGHTNESS);
  ledsV[mapIndex(head % NUM_V, NUM_V, REV_V)] = CHSV((head * 5 + 96) % 255, 255, BRIGHTNESS);
  ledsE[mapIndex(head % NUM_E, NUM_E, REV_E)] = CHSV((head * 5 + 128) % 255, 255, BRIGHTNESS);
  ledsR[mapIndex(head % NUM_R, NUM_R, REV_R)] = CHSV((head * 5 + 160) % 255, 255, BRIGHTNESS);
  head++;
}

// 3: Color Wipe
void effectWipeSmooth() {
  static uint16_t step = 0;
  step++;
  colorWipe(ledsO, NUM_O, REV_O, CHSV((step * 10) % 255, 255, BRIGHTNESS), step % (NUM_O + 1));
  colorWipe(ledsL, NUM_L, REV_L, CHSV((step * 10 + 32) % 255, 255, BRIGHTNESS), step % (NUM_L + 1));
  colorWipe(ledsI, NUM_I, REV_I, CHSV((step * 10 + 64) % 255, 255, BRIGHTNESS), step % (NUM_I + 1));
  colorWipe(ledsV, NUM_V, REV_V, CHSV((step * 10 + 96) % 255, 255, BRIGHTNESS), step % (NUM_V + 1));
  colorWipe(ledsE, NUM_E, REV_E, CHSV((step * 10 + 128) % 255, 255, BRIGHTNESS), step % (NUM_E + 1));
  colorWipe(ledsR, NUM_R, REV_R, CHSV((step * 10 + 160) % 255, 255, BRIGHTNESS), step % (NUM_R + 1));
}

// 4: Sparkle (zufällige Aufblitzer, leichtes Verblassen)
void effectNoiseFlow() {
  static uint16_t t = 0; t += 2;
  for (uint16_t i = 0; i < NUM_O; i++) ledsO[mapIndex(i, NUM_O, REV_O)] = CHSV(inoise8(i * 20, t), 200, BRIGHTNESS);
  for (uint16_t i = 0; i < NUM_L; i++) ledsL[mapIndex(i, NUM_L, REV_L)] = CHSV(inoise8(i * 20, t + 1000), 200, BRIGHTNESS);
  for (uint16_t i = 0; i < NUM_I; i++) ledsI[mapIndex(i, NUM_I, REV_I)] = CHSV(inoise8(i * 20, t + 2000), 200, BRIGHTNESS);
  for (uint16_t i = 0; i < NUM_V; i++) ledsV[mapIndex(i, NUM_V, REV_V)] = CHSV(inoise8(i * 20, t + 3000), 200, BRIGHTNESS);
  for (uint16_t i = 0; i < NUM_E; i++) ledsE[mapIndex(i, NUM_E, REV_E)] = CHSV(inoise8(i * 20, t + 4000), 200, BRIGHTNESS);
  for (uint16_t i = 0; i < NUM_R; i++) ledsR[mapIndex(i, NUM_R, REV_R)] = CHSV(inoise8(i * 20, t + 5000), 200, BRIGHTNESS);
}

// 6: Fire (einfaches Flammensimulation)
void effectFire() {
  for (uint16_t i = 0; i < NUM_O; i++) ledsO[i] = CHSV(random8(), 255, random8(128, 255));
  for (uint16_t i = 0; i < NUM_L; i++) ledsL[i] = CHSV(random8(), 255, random8(128, 255));
  for (uint16_t i = 0; i < NUM_I; i++) ledsI[i] = CHSV(random8(), 255, random8(128, 255));
  for (uint16_t i = 0; i < NUM_V; i++) ledsV[i] = CHSV(random8(), 255, random8(128, 255));
  for (uint16_t i = 0; i < NUM_E; i++) ledsE[i] = CHSV(random8(), 255, random8(128, 255));
  for (uint16_t i = 0; i < NUM_R; i++) ledsR[i] = CHSV(random8(), 255, random8(128, 255));
}

// 7: Wave (Sinus-Helligkeit)
void effectWave() {
  static uint16_t t = 0; t++;
  waveBrightness(ledsO, NUM_O, REV_O, CHSV((t * 5) % 255, 255, BRIGHTNESS), t, 4, 255);
  waveBrightness(ledsL, NUM_L, REV_L, CHSV((t * 5 + 32) % 255, 255, BRIGHTNESS), t, 4, 255);
  waveBrightness(ledsI, NUM_I, REV_I, CHSV((t * 5 + 64) % 255, 255, BRIGHTNESS), t, 4, 255);
  waveBrightness(ledsV, NUM_V, REV_V, CHSV((t * 5 + 96) % 255, 255, BRIGHTNESS), t, 4, 255);
  waveBrightness(ledsE, NUM_E, REV_E, CHSV((t * 5 + 128) % 255, 255, BRIGHTNESS), t, 4, 255);
  waveBrightness(ledsR, NUM_R, REV_R, CHSV((t * 5 + 160) % 255, 255, BRIGHTNESS), t, 4, 255);
}

// 8: Gradient (von Farbe A nach B)
void effectGradientBlend() {
  static uint8_t a = 0; a += 2;
  for (uint16_t i = 0; i < NUM_O; i++) ledsO[i] = CHSV(a + i * 8, 255, 255);
  for (uint16_t i = 0; i < NUM_L; i++) ledsL[i] = CHSV(a + i * 8 + 32, 255, 255);
  for (uint16_t i = 0; i < NUM_I; i++) ledsI[i] = CHSV(a + i * 8 + 64, 255, 255);
  for (uint16_t i = 0; i < NUM_V; i++) ledsV[i] = CHSV(a + i * 8 + 96, 255, 255);
  for (uint16_t i = 0; i < NUM_E; i++) ledsE[i] = CHSV(a + i * 8 + 128, 255, 255);
  for (uint16_t i = 0; i < NUM_R; i++) ledsR[i] = CHSV(a + i * 8 + 160, 255, 255);
}

// 9: Bounce (ein heller Punkt hüpft)
void bounceOne(CRGB* strip, uint16_t n, int16_t &pos, int16_t &dir, CHSV col) {
  // Hintergrund abdunkeln
  for (uint16_t i = 0; i < n; i++) strip[i].fadeToBlackBy(32);
  // Position aktualisieren
  pos += dir;
  if (pos >= (int)n) { pos = n - 1; dir = -1; }
  if (pos < 0) { pos = 0; dir = 1; }
  strip[pos] = col;
}

void setLogicalBounce(CRGB* strip, uint16_t n, bool rev, int16_t &pos, int16_t &dir, CHSV col) {
  for (uint16_t i = 0; i < n; i++) strip[i].fadeToBlackBy(24);
  pos += dir;
  if (pos >= (int)n) { pos = n - 1; dir = -1; }
  if (pos < 0) { pos = 0; dir = 1; }
  strip[mapIndex(pos, n, rev)] = col;
}

void effectBounce() {
  for (uint16_t i = 0; i < NUM_O; i++) ledsO[i].fadeToBlackBy(32);
  for (uint16_t i = 0; i < NUM_L; i++) ledsL[i].fadeToBlackBy(32);
  for (uint16_t i = 0; i < NUM_I; i++) ledsI[i].fadeToBlackBy(32);
  for (uint16_t i = 0; i < NUM_V; i++) ledsV[i].fadeToBlackBy(32);
  for (uint16_t i = 0; i < NUM_E; i++) ledsE[i].fadeToBlackBy(32);
  for (uint16_t i = 0; i < NUM_R; i++) ledsR[i].fadeToBlackBy(32);
  ledsO[random8(NUM_O)] = CHSV(random8(), 255, 255);
  ledsL[random8(NUM_L)] = CHSV(random8(), 255, 255);
  ledsI[random8(NUM_I)] = CHSV(random8(), 255, 255);
  ledsV[random8(NUM_V)] = CHSV(random8(), 255, 255);
  ledsE[random8(NUM_E)] = CHSV(random8(), 255, 255);
  ledsR[random8(NUM_R)] = CHSV(random8(), 255, 255);
}

void effectBreathe() {
  static uint16_t t = 0; t += 2;
  for (uint16_t i = 0; i < NUM_O; i++) {
    uint8_t b = qadd8(64, (sin8(t + i * 6) >> 1));
    ledsO[mapIndex(i, NUM_O, REV_O)] = CHSV((t + i * 10) % 255, 255, b);
  }
  for (uint16_t i = 0; i < NUM_L; i++) {
    uint8_t b = qadd8(64, (sin8(t + i * 6) >> 1));
    ledsL[mapIndex(i, NUM_L, REV_L)] = CHSV((t + i * 10 + 32) % 255, 255, b);
  }
  for (uint16_t i = 0; i < NUM_I; i++) {
    uint8_t b = qadd8(64, (sin8(t + i * 6) >> 1));
    ledsI[mapIndex(i, NUM_I, REV_I)] = CHSV((t + i * 10 + 64) % 255, 255, b);
  }
  for (uint16_t i = 0; i < NUM_V; i++) {
    uint8_t b = qadd8(64, (sin8(t + i * 6) >> 1));
    ledsV[mapIndex(i, NUM_V, REV_V)] = CHSV((t + i * 10 + 96) % 255, 255, b);
  }
  for (uint16_t i = 0; i < NUM_E; i++) {
    uint8_t b = qadd8(64, (sin8(t + i * 6) >> 1));
    ledsE[mapIndex(i, NUM_E, REV_E)] = CHSV((t + i * 10 + 128) % 255, 255, b);
  }
  for (uint16_t i = 0; i < NUM_R; i++) {
    uint8_t b = qadd8(64, (sin8(t + i * 6) >> 1));
    ledsR[mapIndex(i, NUM_R, REV_R)] = CHSV((t + i * 10 + 160) % 255, 255, b);
  }
}

// ===== Zusätzliche sanfte Effekte (10..29) =====
void effectTwoToneWave() {
  static uint16_t t = 0; t += 3;
  for (uint16_t i = 0; i < NUM_O; i++) {
    uint8_t b = qadd8(48, (sin8(t + i * 8) >> 1));
    ledsO[i] = CHSV((t + i * 16) % 255, 255, b);
  }
  for (uint16_t i = 0; i < NUM_L; i++) {
    uint8_t b = qadd8(48, (sin8(t + i * 8) >> 1));
    ledsL[i] = CHSV((t + i * 16 + 32) % 255, 255, b);
  }
  for (uint16_t i = 0; i < NUM_I; i++) {
    uint8_t b = qadd8(48, (sin8(t + i * 8) >> 1));
    ledsI[i] = CHSV((t + i * 16 + 64) % 255, 255, b);
  }
  for (uint16_t i = 0; i < NUM_V; i++) {
    uint8_t b = qadd8(48, (sin8(t + i * 8) >> 1));
    ledsV[i] = CHSV((t + i * 16 + 96) % 255, 255, b);
  }
  for (uint16_t i = 0; i < NUM_E; i++) {
    uint8_t b = qadd8(48, (sin8(t + i * 8) >> 1));
    ledsE[i] = CHSV((t + i * 16 + 128) % 255, 255, b);
  }
  for (uint16_t i = 0; i < NUM_R; i++) {
    uint8_t b = qadd8(48, (sin8(t + i * 8) >> 1));
    ledsR[i] = CHSV((t + i * 16 + 160) % 255, 255, b);
  }
}

void effectDualComet() {
  for (uint16_t i = 0; i < NUM_O; i++) ledsO[i].fadeToBlackBy(20);
  for (uint16_t i = 0; i < NUM_L; i++) ledsL[i].fadeToBlackBy(20);
  for (uint16_t i = 0; i < NUM_I; i++) ledsI[i].fadeToBlackBy(20);
  for (uint16_t i = 0; i < NUM_V; i++) ledsV[i].fadeToBlackBy(20);
  for (uint16_t i = 0; i < NUM_E; i++) ledsE[i].fadeToBlackBy(20);
  for (uint16_t i = 0; i < NUM_R; i++) ledsR[i].fadeToBlackBy(20);
  ledsO[random8(NUM_O)] = CHSV(random8(), 255, 255);
  ledsL[random8(NUM_L)] = CHSV(random8(), 255, 255);
  ledsI[random8(NUM_I)] = CHSV(random8(), 255, 255);
  ledsV[random8(NUM_V)] = CHSV(random8(), 255, 255);
  ledsE[random8(NUM_E)] = CHSV(random8(), 255, 255);
  ledsR[random8(NUM_R)] = CHSV(random8(), 255, 255);
}

void effectPingPongWipe() {
  static int16_t step=0; static int8_t dir=1;
  step += dir;
  if (step >= (int16_t)max(max(max(max(max(NUM_O,NUM_L),NUM_I),NUM_V),NUM_E),NUM_R)) dir = -1;
  if (step < 0) dir = 1;
  colorWipe(ledsO, NUM_O, REV_O, CHSV(0,255,BRIGHTNESS), min((int16_t)NUM_O-1, step));
  colorWipe(ledsL, NUM_L, REV_L, CHSV(32,255,BRIGHTNESS), min((int16_t)NUM_L-1, step));
  colorWipe(ledsI, NUM_I, REV_I, CHSV(64,255,BRIGHTNESS), min((int16_t)NUM_I-1, step));
  colorWipe(ledsV, NUM_V, REV_V, CHSV(96,255,BRIGHTNESS), min((int16_t)NUM_V-1, step));
  colorWipe(ledsE, NUM_E, REV_E, CHSV(160,255,BRIGHTNESS), min((int16_t)NUM_E-1, step));
  colorWipe(ledsR, NUM_R, REV_R, CHSV(192,255,BRIGHTNESS), min((int16_t)NUM_R-1, step));
}

void effectAuroraNoise() {
  static uint16_t t=0; t+=1;
  for (uint16_t i=0;i<NUM_O;i++) ledsO[mapIndex(i,NUM_O,REV_O)] = ColorFromPalette(paletteOcean, inoise8(i*16,t), BRIGHTNESS);
  for (uint16_t i=0;i<NUM_L;i++) ledsL[mapIndex(i,NUM_L,REV_L)] = ColorFromPalette(paletteOcean, inoise8(i*16,t+500), BRIGHTNESS);
  for (uint16_t i=0;i<NUM_I;i++) ledsI[mapIndex(i,NUM_I,REV_I)] = ColorFromPalette(paletteOcean, inoise8(i*16,t+1000), BRIGHTNESS);
  for (uint16_t i=0;i<NUM_V;i++) ledsV[mapIndex(i,NUM_V,REV_V)] = ColorFromPalette(paletteOcean, inoise8(i*16,t+1500), BRIGHTNESS);
  for (uint16_t i=0;i<NUM_E;i++) ledsE[mapIndex(i,NUM_E,REV_E)] = ColorFromPalette(paletteOcean, inoise8(i*16,t+2000), BRIGHTNESS);
  for (uint16_t i=0;i<NUM_R;i++) ledsR[mapIndex(i,NUM_R,REV_R)] = ColorFromPalette(paletteOcean, inoise8(i*16,t+2500), BRIGHTNESS);
}

void effectConfettiSoft() {
  static uint16_t t=0; t++;
  for (uint16_t i=0;i<NUM_O;i++) ledsO[i].fadeToBlackBy(12);
  for (uint16_t i=0;i<NUM_L;i++) ledsL[i].fadeToBlackBy(12);
  for (uint16_t i=0;i<NUM_I;i++) ledsI[i].fadeToBlackBy(12);
  for (uint16_t i=0;i<NUM_V;i++) ledsV[i].fadeToBlackBy(12);
  for (uint16_t i=0;i<NUM_E;i++) ledsE[i].fadeToBlackBy(12);
  for (uint16_t i=0;i<NUM_R;i++) ledsR[i].fadeToBlackBy(12);
  if (random8() < 16) ledsO[mapIndex(random8(NUM_O), NUM_O, REV_O)] += CHSV((t/4 + random8())%255,200,220);
  if (random8() < 16) ledsL[mapIndex(random8(NUM_L), NUM_L, REV_L)] += CHSV((t/4 + random8())%255,200,220);
  if (random8() < 16) ledsI[mapIndex(random8(NUM_I), NUM_I, REV_I)] += CHSV((t/4 + random8())%255,200,220);
  if (random8() < 16) ledsV[mapIndex(random8(NUM_V), NUM_V, REV_V)] += CHSV((t/4 + random8())%255,200,220);
  if (random8() < 16) ledsE[mapIndex(random8(NUM_E), NUM_E, REV_E)] += CHSV((t/4 + random8())%255,200,220);
  if (random8() < 16) ledsR[mapIndex(random8(NUM_R), NUM_R, REV_R)] += CHSV((t/4 + random8())%255,200,220);
}

void effectLavaLamp() {
  static uint16_t t=0; t++;
  for (uint16_t i=0;i<NUM_O;i++) ledsO[mapIndex(i,NUM_O,REV_O)] = CHSV(0,200, qadd8(64, inoise8(i*10,t)));
  for (uint16_t i=0;i<NUM_L;i++) ledsL[mapIndex(i,NUM_L,REV_L)] = CHSV(32,200, qadd8(64, inoise8(i*10,t+500)));
  for (uint16_t i=0;i<NUM_I;i++) ledsI[mapIndex(i,NUM_I,REV_I)] = CHSV(64,200, qadd8(64, inoise8(i*10,t+1000)));
  for (uint16_t i=0;i<NUM_V;i++) ledsV[mapIndex(i,NUM_V,REV_V)] = CHSV(96,200, qadd8(64, inoise8(i*10,t+1500)));
  for (uint16_t i=0;i<NUM_E;i++) ledsE[mapIndex(i,NUM_E,REV_E)] = CHSV(160,200, qadd8(64, inoise8(i*10,t+2000)));
  for (uint16_t i=0;i<NUM_R;i++) ledsR[mapIndex(i,NUM_R,REV_R)] = CHSV(192,200, qadd8(64, inoise8(i*10,t+2500)));
}

void effectHueRotate() {
  static uint16_t t = 0; t++;
  for (uint16_t i = 0; i < NUM_O; i++) ledsO[mapIndex(i, NUM_O, REV_O)] = CHSV((t + i * 10) % 255, 255, sin8(t + i * 5));
  for (uint16_t i = 0; i < NUM_L; i++) ledsL[mapIndex(i, NUM_L, REV_L)] = CHSV((t + i * 10 + 32) % 255, 255, sin8(t + i * 5));
  for (uint16_t i = 0; i < NUM_I; i++) ledsI[mapIndex(i, NUM_I, REV_I)] = CHSV((t + i * 10 + 64) % 255, 255, sin8(t + i * 5));
  for (uint16_t i = 0; i < NUM_V; i++) ledsV[mapIndex(i, NUM_V, REV_V)] = CHSV((t + i * 10 + 96) % 255, 255, sin8(t + i * 5));
  for (uint16_t i = 0; i < NUM_E; i++) ledsE[mapIndex(i, NUM_E, REV_E)] = CHSV((t + i * 10 + 128) % 255, 255, sin8(t + i * 5));
  for (uint16_t i = 0; i < NUM_R; i++) ledsR[mapIndex(i, NUM_R, REV_R)] = CHSV((t + i * 10 + 160) % 255, 255, sin8(t + i * 5));
}

void effectWarmCoolShift() {
  static uint16_t t=0; t+=1;
  static uint8_t a=0; a+=1;
  for (uint16_t i=0;i<NUM_O;i++) ledsO[mapIndex(i,NUM_O,REV_O)] = CHSV(a + i*2, 255, qadd8(64,(sin8(t + i*12)>>1)));
  for (uint16_t i=0;i<NUM_L;i++) ledsL[mapIndex(i,NUM_L,REV_L)] = CHSV(8+a + i*2, 255, qadd8(64,(sin8(t + i*12)>>1)));
  for (uint16_t i=0;i<NUM_I;i++) ledsI[mapIndex(i,NUM_I,REV_I)] = CHSV(16+a + i*2, 255, qadd8(64,(sin8(t + i*12)>>1)));
  for (uint16_t i=0;i<NUM_V;i++) ledsV[mapIndex(i,NUM_V,REV_V)] = CHSV(24+a + i*2, 255, qadd8(64,(sin8(t + i*12)>>1)));
  for (uint16_t i=0;i<NUM_E;i++) ledsE[mapIndex(i,NUM_E,REV_E)] = CHSV(160+a + i*2,255,qadd8(64,(sin8(t + i*12)>>1)));
  for (uint16_t i=0;i<NUM_R;i++) ledsR[mapIndex(i,NUM_R,REV_R)] = CHSV(192+a + i*2,255,qadd8(64,(sin8(t + i*12)>>1)));
}

void effectMirrorGradient() {
  static uint8_t shift = 0; shift++;
  for (uint16_t i = 0; i < NUM_O; i++) ledsO[i] = CHSV(qadd8(0, i*6 + shift), 255, BRIGHTNESS);
  for (uint16_t i = 0; i < NUM_L; i++) ledsL[i] = CHSV(qadd8(32, i*6 + shift), 255, BRIGHTNESS);
  for (uint16_t i = 0; i < NUM_I; i++) ledsI[i] = CHSV(qadd8(64, i*6 + shift), 255, BRIGHTNESS);
  for (uint16_t i = 0; i < NUM_V; i++) ledsV[i] = CHSV(qadd8(96, i*6 + shift), 255, BRIGHTNESS);
  for (uint16_t i = 0; i < NUM_E; i++) ledsE[i] = CHSV(qadd8(160, i*6 + shift), 255, BRIGHTNESS);
  for (uint16_t i = 0; i < NUM_R; i++) ledsR[i] = CHSV(qadd8(192, i*6 + shift), 255, BRIGHTNESS);
}

void effectLettersPulse() {
  static uint16_t t = 0; t++;
  for (uint16_t i = 0; i < NUM_O; i++) ledsO[mapIndex(i, NUM_O, REV_O)] = CHSV((t + i * 10) % 255, 255, sin8(t + i * 5));
  for (uint16_t i = 0; i < NUM_L; i++) ledsL[mapIndex(i, NUM_L, REV_L)] = CHSV((t + i * 10 + 32) % 255, 255, sin8(t + i * 5));
  for (uint16_t i = 0; i < NUM_I; i++) ledsI[mapIndex(i, NUM_I, REV_I)] = CHSV((t + i * 10 + 64) % 255, 255, sin8(t + i * 5));
  for (uint16_t i = 0; i < NUM_V; i++) ledsV[mapIndex(i, NUM_V, REV_V)] = CHSV((t + i * 10 + 96) % 255, 255, sin8(t + i * 5));
  for (uint16_t i = 0; i < NUM_E; i++) ledsE[mapIndex(i, NUM_E, REV_E)] = CHSV((t + i * 10 + 128) % 255, 255, sin8(t + i * 5));
  for (uint16_t i = 0; i < NUM_R; i++) ledsR[mapIndex(i, NUM_R, REV_R)] = CHSV((t + i * 10 + 160) % 255, 255, sin8(t + i * 5));
}

void effectSoftSparkle() {
  // Sanfte, langsame Helligkeitswellen pro Buchstabe
  static uint16_t t = 0; t += 2;
  for (uint16_t i = 0; i < NUM_O; i++) ledsO[mapIndex(i,NUM_O,REV_O)] = CHSV((t/8) % 255, 255, qadd8(48, (sin8(t + i*10) >> 1)));
  for (uint16_t i = 0; i < NUM_L; i++) ledsL[mapIndex(i,NUM_L,REV_L)] = CHSV(((t/8)+32) % 255, 255, qadd8(48, (sin8(t + i*10) >> 1)));
  for (uint16_t i = 0; i < NUM_I; i++) ledsI[mapIndex(i,NUM_I,REV_I)] = CHSV(((t/8)+64) % 255, 255, qadd8(48, (sin8(t + i*10) >> 1)));
  for (uint16_t i = 0; i < NUM_V; i++) ledsV[mapIndex(i,NUM_V,REV_V)] = CHSV(((t/8)+96) % 255, 255, qadd8(48, (sin8(t + i*10) >> 1)));
  for (uint16_t i = 0; i < NUM_E; i++) ledsE[mapIndex(i,NUM_E,REV_E)] = CHSV(((t/8)+128) % 255,255, qadd8(48, (sin8(t + i*10) >> 1)));
  for (uint16_t i = 0; i < NUM_R; i++) ledsR[mapIndex(i,NUM_R,REV_R)] = CHSV(((t/8)+160) % 255,255, qadd8(48, (sin8(t + i*10) >> 1)));
}

void effectStaircaseBrightness() {
  uint16_t dO = (NUM_O>1)? (NUM_O-1) : 1;
  uint16_t dL = (NUM_L>1)? (NUM_L-1) : 1;
  uint16_t dI = (NUM_I>1)? (NUM_I-1) : 1;
  uint16_t dV = (NUM_V>1)? (NUM_V-1) : 1;
  uint16_t dE = (NUM_E>1)? (NUM_E-1) : 1;
  uint16_t dR = (NUM_R>1)? (NUM_R-1) : 1;
  for (uint16_t i=0;i<NUM_O;i++) ledsO[mapIndex(i,NUM_O,REV_O)] = CHSV(random8(),255, (uint8_t)((i*255)/dO));
  for (uint16_t i=0;i<NUM_L;i++) ledsL[mapIndex(i,NUM_L,REV_L)] = CHSV(random8(),255,(uint8_t)((i*255)/dL));
  for (uint16_t i=0;i<NUM_I;i++) ledsI[mapIndex(i,NUM_I,REV_I)] = CHSV(random8(),255,(uint8_t)((i*255)/dI));
  for (uint16_t i=0;i<NUM_V;i++) ledsV[mapIndex(i,NUM_V,REV_V)] = CHSV(random8(),255,(uint8_t)((i*255)/dV));
  for (uint16_t i=0;i<NUM_E;i++) ledsE[mapIndex(i,NUM_E,REV_E)] = CHSV(random8(),255,(uint8_t)((i*255)/dE));
  for (uint16_t i=0;i<NUM_R;i++) ledsR[mapIndex(i,NUM_R,REV_R)] = CHSV(random8(),255,(uint8_t)((i*255)/dR));
}

void effectPaletteSunset() {
  static uint16_t t=0; t+=1;
  for (uint16_t i=0;i<NUM_O;i++) ledsO[mapIndex(i,NUM_O,REV_O)] = CHSV(random8(),255,BRIGHTNESS);
  for (uint16_t i=0;i<NUM_L;i++) ledsL[mapIndex(i,NUM_L,REV_L)] = CHSV(random8(),255,BRIGHTNESS);
  for (uint16_t i=0;i<NUM_I;i++) ledsI[mapIndex(i,NUM_I,REV_I)] = CHSV(random8(),255,BRIGHTNESS);
  for (uint16_t i=0;i<NUM_V;i++) ledsV[mapIndex(i,NUM_V,REV_V)] = CHSV(random8(),255,BRIGHTNESS);
  for (uint16_t i=0;i<NUM_E;i++) ledsE[mapIndex(i,NUM_E,REV_E)] = CHSV(random8(),255,BRIGHTNESS);
  for (uint16_t i=0;i<NUM_R;i++) ledsR[mapIndex(i,NUM_R,REV_R)] = CHSV(random8(),255,BRIGHTNESS);
}

// Ruhiger Verlauf über die Buchstaben (Ersatz für sehr schnelle Effekte)
void effectGentleLettersChase() {
  static uint16_t t = 0; t++;
  uint8_t phase = (t / 20) % 6;
  nscale8_video(ledsO, NUM_O, 240);
  nscale8_video(ledsL, NUM_L, 240);
  nscale8_video(ledsI, NUM_I, 240);
  nscale8_video(ledsV, NUM_V, 240);
  nscale8_video(ledsE, NUM_E, 240);
  nscale8_video(ledsR, NUM_R, 240);
  uint8_t b = qadd8(64, (sin8(t * 4) >> 1));
  if (phase == 0) for (uint16_t i=0;i<NUM_O;i++) ledsO[mapIndex(i,NUM_O,REV_O)] = CHSV((t/4)%255,255,b);
  if (phase == 1) for (uint16_t i=0;i<NUM_L;i++) ledsL[mapIndex(i,NUM_L,REV_L)] = CHSV(((t/4)+32)%255,255,b);
  if (phase == 2) for (uint16_t i=0;i<NUM_I;i++) ledsI[mapIndex(i,NUM_I,REV_I)] = CHSV(((t/4)+64)%255,255,b);
  if (phase == 3) for (uint16_t i=0;i<NUM_V;i++) ledsV[mapIndex(i,NUM_V,REV_V)] = CHSV(((t/4)+96)%255,255,b);
  if (phase == 4) for (uint16_t i=0;i<NUM_E;i++) ledsE[mapIndex(i,NUM_E,REV_E)] = CHSV(((t/4)+128)%255,255,b);
  if (phase == 5) for (uint16_t i=0;i<NUM_R;i++) ledsR[mapIndex(i,NUM_R,REV_R)] = CHSV(((t/4)+160)%255,255,b);
}

void effectPaletteOcean() {
  static uint16_t t=0; t+=1;
  for (uint16_t i=0;i<NUM_O;i++) ledsO[mapIndex(i,NUM_O,REV_O)] = CHSV(random8(),255,BRIGHTNESS);
  for (uint16_t i=0;i<NUM_L;i++) ledsL[mapIndex(i,NUM_L,REV_L)] = CHSV(random8(),255,BRIGHTNESS);
  for (uint16_t i=0;i<NUM_I;i++) ledsI[mapIndex(i,NUM_I,REV_I)] = CHSV(random8(),255,BRIGHTNESS);
  for (uint16_t i=0;i<NUM_V;i++) ledsV[mapIndex(i,NUM_V,REV_V)] = CHSV(random8(),255,BRIGHTNESS);
  for (uint16_t i=0;i<NUM_E;i++) ledsE[mapIndex(i,NUM_E,REV_E)] = CHSV(random8(),255,BRIGHTNESS);
  for (uint16_t i=0;i<NUM_R;i++) ledsR[mapIndex(i,NUM_R,REV_R)] = CHSV(random8(),255,BRIGHTNESS);
}

void effectPaletteForest() {
  static uint16_t t=0; t+=1;
  for (uint16_t i=0;i<NUM_O;i++) ledsO[mapIndex(i,NUM_O,REV_O)] = CHSV(random8(),255,BRIGHTNESS);
  for (uint16_t i=0;i<NUM_L;i++) ledsL[mapIndex(i,NUM_L,REV_L)] = CHSV(random8(),255,BRIGHTNESS);
  for (uint16_t i=0;i<NUM_I;i++) ledsI[mapIndex(i,NUM_I,REV_I)] = CHSV(random8(),255,BRIGHTNESS);
  for (uint16_t i=0;i<NUM_V;i++) ledsV[mapIndex(i,NUM_V,REV_V)] = CHSV(random8(),255,BRIGHTNESS);
  for (uint16_t i=0;i<NUM_E;i++) ledsE[mapIndex(i,NUM_E,REV_E)] = CHSV(random8(),255,BRIGHTNESS);
  for (uint16_t i=0;i<NUM_R;i++) ledsR[mapIndex(i,NUM_R,REV_R)] = CHSV(random8(),255,BRIGHTNESS);
}

void effectPaletteCloud() {
  static uint16_t t=0; t+=1;
  for (uint16_t i=0;i<NUM_O;i++) ledsO[mapIndex(i,NUM_O,REV_O)] = CHSV(random8(),255,BRIGHTNESS);
  for (uint16_t i=0;i<NUM_L;i++) ledsL[mapIndex(i,NUM_L,REV_L)] = CHSV(random8(),255,BRIGHTNESS);
  for (uint16_t i=0;i<NUM_I;i++) ledsI[mapIndex(i,NUM_I,REV_I)] = CHSV(random8(),255,BRIGHTNESS);
  for (uint16_t i=0;i<NUM_V;i++) ledsV[mapIndex(i,NUM_V,REV_V)] = CHSV(random8(),255,BRIGHTNESS);
  for (uint16_t i=0;i<NUM_E;i++) ledsE[mapIndex(i,NUM_E,REV_E)] = CHSV(random8(),255,BRIGHTNESS);
  for (uint16_t i=0;i<NUM_R;i++) ledsR[mapIndex(i,NUM_R,REV_R)] = CHSV(random8(),255,BRIGHTNESS);
}

#endif // Ende alter Effekte vor neuen
// ===== Neue 30 Effekte =====
static uint8_t fxHue=0;

#if 0 // Original definierten neuen Effekte (umfangreich) temporär deaktiviert zur Größenreduzierung
void newEffect01(){ fxHue+=1; for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=CHSV(fxHue+i*4,255,qadd8(64,(sin8(i*10+fxHue)>>1))); for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=CHSV(fxHue+32+i*4,255,qadd8(64,(sin8(i*10+fxHue)>>1))); for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=CHSV(fxHue+64+i*4,255,qadd8(64,(sin8(i*10+fxHue)>>1))); for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=CHSV(fxHue+96+i*4,255,qadd8(64,(sin8(i*10+fxHue)>>1))); for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=CHSV(fxHue+128+i*4,255,qadd8(64,(sin8(i*10+fxHue)>>1))); for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=CHSV(fxHue+160+i*4,255,qadd8(64,(sin8(i*10+fxHue)>>1))); }
void newEffect02(){ fxHue+=1; for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=CHSV(fxHue,255,qadd8(48,(sin8(fxHue+i*14)>>1))); for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=CHSV(fxHue+24,255,qadd8(48,(sin8(fxHue+i*14)>>1))); for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=CHSV(fxHue+48,255,qadd8(48,(sin8(fxHue+i*14)>>1))); for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=CHSV(fxHue+72,255,qadd8(48,(sin8(fxHue+i*14)>>1))); for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=CHSV(fxHue+96,255,qadd8(48,(sin8(fxHue+i*14)>>1))); for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=CHSV(fxHue+120,255,qadd8(48,(sin8(fxHue+i*14)>>1))); }
void newEffect03(){ static uint16_t t=0;t++; for(uint16_t i=0;i<NUM_O;i++) { ledsO[i].fadeToBlackBy(18);} ledsO[mapIndex((t/3)%NUM_O,NUM_O,REV_O)]=CHSV((t)%255,255,255); for(uint16_t i=0;i<NUM_L;i++){ ledsL[i].fadeToBlackBy(18);} ledsL[mapIndex((t/3)%NUM_L,NUM_L,REV_L)]=CHSV((t+32)%255,255,255); for(uint16_t i=0;i<NUM_I;i++){ ledsI[i].fadeToBlackBy(18);} ledsI[mapIndex((t/3)%NUM_I,NUM_I,REV_I)]=CHSV((t+64)%255,255,255); for(uint16_t i=0;i<NUM_V;i++){ ledsV[i].fadeToBlackBy(18);} ledsV[mapIndex((t/3)%NUM_V,NUM_V,REV_V)]=CHSV((t+96)%255,255,255); for(uint16_t i=0;i<NUM_E;i++){ ledsE[i].fadeToBlackBy(18);} ledsE[mapIndex((t/3)%NUM_E,NUM_E,REV_E)]=CHSV((t+128)%255,255,255); for(uint16_t i=0;i<NUM_R;i++){ ledsR[i].fadeToBlackBy(18);} ledsR[mapIndex((t/3)%NUM_R,NUM_R,REV_R)]=CHSV((t+160)%255,255,255); }
void newEffect04(){ static uint16_t t=0;t+=2; for(uint16_t i=0;i<NUM_O;i++) ledsO[mapIndex(i,NUM_O,REV_O)]=ColorFromPalette(paletteOcean, inoise8(i*12,t), qadd8(64,(sin8(t+i*8)>>1))); for(uint16_t i=0;i<NUM_L;i++) ledsL[mapIndex(i,NUM_L,REV_L)]=ColorFromPalette(paletteOcean, inoise8(i*12,t+400), qadd8(64,(sin8(t+i*8)>>1))); for(uint16_t i=0;i<NUM_I;i++) ledsI[mapIndex(i,NUM_I,REV_I)]=ColorFromPalette(paletteOcean, inoise8(i*12,t+800), qadd8(64,(sin8(t+i*8)>>1))); for(uint16_t i=0;i<NUM_V;i++) ledsV[mapIndex(i,NUM_V,REV_V)]=ColorFromPalette(paletteOcean, inoise8(i*12,t+1200), qadd8(64,(sin8(t+i*8)>>1))); for(uint16_t i=0;i<NUM_E;i++) ledsE[mapIndex(i,NUM_E,REV_E)]=ColorFromPalette(paletteOcean, inoise8(i*12,t+1600), qadd8(64,(sin8(t+i*8)>>1))); for(uint16_t i=0;i<NUM_R;i++) ledsR[mapIndex(i,NUM_R,REV_R)]=ColorFromPalette(paletteOcean, inoise8(i*12,t+2000), qadd8(64,(sin8(t+i*8)>>1))); }
void newEffect05(){ static uint16_t t=0;t+=2; for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=CHSV((t/3+i*10)%255,255,qadd8(56,(sin8(t+i*12)>>1))); for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=CHSV(((t/3)+32+i*10)%255,255,qadd8(56,(sin8(t+i*12)>>1))); for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=CHSV(((t/3)+64+i*10)%255,255,qadd8(56,(sin8(t+i*12)>>1))); for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=CHSV(((t/3)+96+i*10)%255,255,qadd8(56,(sin8(t+i*12)>>1))); for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=CHSV(((t/3)+128+i*10)%255,255,qadd8(56,(sin8(t+i*12)>>1))); for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=CHSV(((t/3)+160+i*10)%255,255,qadd8(56,(sin8(t+i*12)>>1))); }
void newEffect06(){ static uint16_t t=0;t+=1; for(uint16_t i=0;i<NUM_O;i++) ledsO[i].fadeToBlackBy(22); ledsO[random8(NUM_O)]=CHSV((t)%255,255,220); for(uint16_t i=0;i<NUM_L;i++) ledsL[i].fadeToBlackBy(22); ledsL[random8(NUM_L)]=CHSV((t+32)%255,255,220); for(uint16_t i=0;i<NUM_I;i++) ledsI[i].fadeToBlackBy(22); ledsI[random8(NUM_I)]=CHSV((t+64)%255,255,220); for(uint16_t i=0;i<NUM_V;i++) ledsV[i].fadeToBlackBy(22); ledsV[random8(NUM_V)]=CHSV((t+96)%255,255,220); for(uint16_t i=0;i<NUM_E;i++) ledsE[i].fadeToBlackBy(22); ledsE[random8(NUM_E)]=CHSV((t+128)%255,255,220); for(uint16_t i=0;i<NUM_R;i++) ledsR[i].fadeToBlackBy(22); ledsR[random8(NUM_R)]=CHSV((t+160)%255,255,220); }
void newEffect07(){ static uint16_t t=0;t+=2; for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=ColorFromPalette(paletteSunset, (i*8+t)%255, qadd8(64,(sin8(t+i*10)>>1))); for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=ColorFromPalette(paletteSunset, (i*8+t+32)%255, qadd8(64,(sin8(t+i*10)>>1))); for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=ColorFromPalette(paletteSunset, (i*8+t+64)%255, qadd8(64,(sin8(t+i*10)>>1))); for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=ColorFromPalette(paletteSunset, (i*8+t+96)%255, qadd8(64,(sin8(t+i*10)>>1))); for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=ColorFromPalette(paletteSunset, (i*8+t+128)%255, qadd8(64,(sin8(t+i*10)>>1))); for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=ColorFromPalette(paletteSunset, (i*8+t+160)%255, qadd8(64,(sin8(t+i*10)>>1))); }
void newEffect08(){ static uint16_t t=0;t+=2; for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=CHSV((fxHue+i*7)%255,255,qadd8(40,(sin8(t+i*9)>>1))); for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=CHSV((fxHue+24+i*7)%255,255,qadd8(40,(sin8(t+i*9)>>1))); for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=CHSV((fxHue+48+i*7)%255,255,qadd8(40,(sin8(t+i*9)>>1))); for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=CHSV((fxHue+72+i*7)%255,255,qadd8(40,(sin8(t+i*9)>>1))); for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=CHSV((fxHue+96+i*7)%255,255,qadd8(40,(sin8(t+i*9)>>1))); for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=CHSV((fxHue+120+i*7)%255,255,qadd8(40,(sin8(t+i*9)>>1))); }
void newEffect09(){ static uint16_t t=0;t+=1; for(uint16_t i=0;i<NUM_O;i++){ ledsO[i].fadeToBlackBy(20);} ledsO[mapIndex((t/4)%NUM_O,NUM_O,REV_O)]+=CHSV((fxHue)%255,255,255); for(uint16_t i=0;i<NUM_L;i++){ ledsL[i].fadeToBlackBy(20);} ledsL[mapIndex((t/4)%NUM_L,NUM_L,REV_L)]+=CHSV((fxHue+32)%255,255,255); for(uint16_t i=0;i<NUM_I;i++){ ledsI[i].fadeToBlackBy(20);} ledsI[mapIndex((t/4)%NUM_I,NUM_I,REV_I)]+=CHSV((fxHue+64)%255,255,255); for(uint16_t i=0;i<NUM_V;i++){ ledsV[i].fadeToBlackBy(20);} ledsV[mapIndex((t/4)%NUM_V,NUM_V,REV_V)]+=CHSV((fxHue+96)%255,255,255); for(uint16_t i=0;i<NUM_E;i++){ ledsE[i].fadeToBlackBy(20);} ledsE[mapIndex((t/4)%NUM_E,NUM_E,REV_E)]+=CHSV((fxHue+128)%255,255,255); for(uint16_t i=0;i<NUM_R;i++){ ledsR[i].fadeToBlackBy(20);} ledsR[mapIndex((t/4)%NUM_R,NUM_R,REV_R)]+=CHSV((fxHue+160)%255,255,255); }
void newEffect10(){ static uint16_t t=0;t+=2; for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=ColorFromPalette(paletteForest, inoise8(i*10,t), qadd8(56,(sin8(t+i*11)>>1))); for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=ColorFromPalette(paletteForest, inoise8(i*10,t+600), qadd8(56,(sin8(t+i*11)>>1))); for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=ColorFromPalette(paletteForest, inoise8(i*10,t+1200), qadd8(56,(sin8(t+i*11)>>1))); for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=ColorFromPalette(paletteForest, inoise8(i*10,t+1800), qadd8(56,(sin8(t+i*11)>>1))); for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=ColorFromPalette(paletteForest, inoise8(i*10,t+2400), qadd8(56,(sin8(t+i*11)>>1))); for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=ColorFromPalette(paletteForest, inoise8(i*10,t+3000), qadd8(56,(sin8(t+i*11)>>1))); }
void newEffect11(){ static uint16_t t=0;t+=2; for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=CHSV((fxHue+i*5)%255,255,qadd8(50,(sin8(t+i*7)>>1))); for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=CHSV((fxHue+20+i*5)%255,255,qadd8(50,(sin8(t+i*7)>>1))); for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=CHSV((fxHue+40+i*5)%255,255,qadd8(50,(sin8(t+i*7)>>1))); for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=CHSV((fxHue+60+i*5)%255,255,qadd8(50,(sin8(t+i*7)>>1))); for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=CHSV((fxHue+80+i*5)%255,255,qadd8(50,(sin8(t+i*7)>>1))); for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=CHSV((fxHue+100+i*5)%255,255,qadd8(50,(sin8(t+i*7)>>1))); }
void newEffect12(){ static uint16_t t=0;t+=1; for(uint16_t i=0;i<NUM_O;i++){ ledsO[i].fadeToBlackBy(18);} ledsO[random8(NUM_O)]+=CHSV((fxHue+t)%255,255,230); for(uint16_t i=0;i<NUM_L;i++){ ledsL[i].fadeToBlackBy(18);} ledsL[random8(NUM_L)]+=CHSV((fxHue+t+32)%255,255,230); for(uint16_t i=0;i<NUM_I;i++){ ledsI[i].fadeToBlackBy(18);} ledsI[random8(NUM_I)]+=CHSV((fxHue+t+64)%255,255,230); for(uint16_t i=0;i<NUM_V;i++){ ledsV[i].fadeToBlackBy(18);} ledsV[random8(NUM_V)]+=CHSV((fxHue+t+96)%255,255,230); for(uint16_t i=0;i<NUM_E;i++){ ledsE[i].fadeToBlackBy(18);} ledsE[random8(NUM_E)]+=CHSV((fxHue+t+128)%255,255,230); for(uint16_t i=0;i<NUM_R;i++){ ledsR[i].fadeToBlackBy(18);} ledsR[random8(NUM_R)]+=CHSV((fxHue+t+160)%255,255,230); }
void newEffect13(){ static uint16_t t=0;t+=2; int16_t step=(t/5); colorWipe(ledsO,NUM_O,REV_O,CHSV((fxHue)%255,255,BRIGHTNESS), min((int16_t)NUM_O-1, step% (NUM_O+1))); colorWipe(ledsL,NUM_L,REV_L,CHSV((fxHue+32)%255,255,BRIGHTNESS), min((int16_t)NUM_L-1, step% (NUM_L+1))); colorWipe(ledsI,NUM_I,REV_I,CHSV((fxHue+64)%255,255,BRIGHTNESS), min((int16_t)NUM_I-1, step% (NUM_I+1))); colorWipe(ledsV,NUM_V,REV_V,CHSV((fxHue+96)%255,255,BRIGHTNESS), min((int16_t)NUM_V-1, step% (NUM_V+1))); colorWipe(ledsE,NUM_E,REV_E,CHSV((fxHue+128)%255,255,BRIGHTNESS), min((int16_t)NUM_E-1, step% (NUM_E+1))); colorWipe(ledsR,NUM_R,REV_R,CHSV((fxHue+160)%255,255,BRIGHTNESS), min((int16_t)NUM_R-1, step% (NUM_R+1))); }
void newEffect14(){ static uint16_t t=0;t+=2; for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=CHSV((t/3+i*8)%255,255,qadd8(60,(sin8(t+i*9)>>1))); for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=CHSV(((t/3)+24+i*8)%255,255,qadd8(60,(sin8(t+i*9)>>1))); for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=CHSV(((t/3)+48+i*8)%255,255,qadd8(60,(sin8(t+i*9)>>1))); for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=CHSV(((t/3)+72+i*8)%255,255,qadd8(60,(sin8(t+i*9)>>1))); for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=CHSV(((t/3)+96+i*8)%255,255,qadd8(60,(sin8(t+i*9)>>1))); for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=CHSV(((t/3)+120+i*8)%255,255,qadd8(60,(sin8(t+i*9)>>1))); }
void newEffect15(){ static uint16_t t=0;t+=1; for(uint16_t i=0;i<NUM_O;i++){ ledsO[i].fadeToBlackBy(24);} if(random8()<10) ledsO[random8(NUM_O)]+=CHSV((fxHue+t)%255,255,220); for(uint16_t i=0;i<NUM_L;i++){ ledsL[i].fadeToBlackBy(24);} if(random8()<10) ledsL[random8(NUM_L)]+=CHSV((fxHue+t+32)%255,255,220); for(uint16_t i=0;i<NUM_I;i++){ ledsI[i].fadeToBlackBy(24);} if(random8()<10) ledsI[random8(NUM_I)]+=CHSV((fxHue+t+64)%255,255,220); for(uint16_t i=0;i<NUM_V;i++){ ledsV[i].fadeToBlackBy(24);} if(random8()<10) ledsV[random8(NUM_V)]+=CHSV((fxHue+t+96)%255,255,220); for(uint16_t i=0;i<NUM_E;i++){ ledsE[i].fadeToBlackBy(24);} if(random8()<10) ledsE[random8(NUM_E)]+=CHSV((fxHue+t+128)%255,255,220); for(uint16_t i=0;i<NUM_R;i++){ ledsR[i].fadeToBlackBy(24);} if(random8()<10) ledsR[random8(NUM_R)]+=CHSV((fxHue+t+160)%255,255,220); }
void newEffect16(){ static uint16_t t=0;t+=2; for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=CHSV((fxHue+i*3)%255,255,qadd8(64,(inoise8(i*12,t)>>2))); for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=CHSV((fxHue+24+i*3)%255,255,qadd8(64,(inoise8(i*12,t+500)>>2))); for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=CHSV((fxHue+48+i*3)%255,255,qadd8(64,(inoise8(i*12,t+1000)>>2))); for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=CHSV((fxHue+72+i*3)%255,255,qadd8(64,(inoise8(i*12,t+1500)>>2))); for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=CHSV((fxHue+96+i*3)%255,255,qadd8(64,(inoise8(i*12,t+2000)>>2))); for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=CHSV((fxHue+120+i*3)%255,255,qadd8(64,(inoise8(i*12,t+2500)>>2))); }
void newEffect17(){ static uint16_t t=0;t+=2; for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=CHSV((fxHue+t/5)%255,255,qadd8(56,(sin8(t+i*15)>>1))); for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=CHSV((fxHue+32+t/5)%255,255,qadd8(56,(sin8(t+i*15)>>1))); for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=CHSV((fxHue+64+t/5)%255,255,qadd8(56,(sin8(t+i*15)>>1))); for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=CHSV((fxHue+96+t/5)%255,255,qadd8(56,(sin8(t+i*15)>>1))); for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=CHSV((fxHue+128+t/5)%255,255,qadd8(56,(sin8(t+i*15)>>1))); for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=CHSV((fxHue+160+t/5)%255,255,qadd8(56,(sin8(t+i*15)>>1))); }
void newEffect18(){ static uint16_t t=0;t+=2; for(uint16_t i=0;i<NUM_O;i++){ uint8_t b=qadd8(50,(sin8(t+i*10)>>1)); ledsO[mapIndex(i,NUM_O,REV_O)]=CHSV(fxHue+i*6,255,b);} for(uint16_t i=0;i<NUM_L;i++){ uint8_t b=qadd8(50,(sin8(t+i*10)>>1)); ledsL[mapIndex(i,NUM_L,REV_L)]=CHSV(fxHue+24+i*6,255,b);} for(uint16_t i=0;i<NUM_I;i++){ uint8_t b=qadd8(50,(sin8(t+i*10)>>1)); ledsI[mapIndex(i,NUM_I,REV_I)]=CHSV(fxHue+48+i*6,255,b);} for(uint16_t i=0;i<NUM_V;i++){ uint8_t b=qadd8(50,(sin8(t+i*10)>>1)); ledsV[mapIndex(i,NUM_V,REV_V)]=CHSV(fxHue+72+i*6,255,b);} for(uint16_t i=0;i<NUM_E;i++){ uint8_t b=qadd8(50,(sin8(t+i*10)>>1)); ledsE[mapIndex(i,NUM_E,REV_E)]=CHSV(fxHue+96+i*6,255,b);} for(uint16_t i=0;i<NUM_R;i++){ uint8_t b=qadd8(50,(sin8(t+i*10)>>1)); ledsR[mapIndex(i,NUM_R,REV_R)]=CHSV(fxHue+120+i*6,255,b);} }
void newEffect19(){ static uint16_t t=0;t+=1; uint8_t phase=(t/30)%6; nscale8_video(ledsO,NUM_O,240); nscale8_video(ledsL,NUM_L,240); nscale8_video(ledsI,NUM_I,240); nscale8_video(ledsV,NUM_V,240); nscale8_video(ledsE,NUM_E,240); nscale8_video(ledsR,NUM_R,240); uint8_t b=qadd8(60,(sin8(t*4)>>1)); if(phase==0) for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=CHSV((fxHue)%255,255,b); if(phase==1) for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=CHSV((fxHue+32)%255,255,b); if(phase==2) for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=CHSV((fxHue+64)%255,255,b); if(phase==3) for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=CHSV((fxHue+96)%255,255,b); if(phase==4) for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=CHSV((fxHue+128)%255,255,b); if(phase==5) for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=CHSV((fxHue+160)%255,255,b); }
void newEffect20(){ static uint16_t t=0;t+=2; for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=CHSV((fxHue)%255,255,(uint8_t)((i*255)/max((uint16_t)1,NUM_O-1))); for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=CHSV((fxHue+32)%255,255,(uint8_t)((i*255)/max((uint16_t)1,NUM_L-1))); for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=CHSV((fxHue+64)%255,255,(uint8_t)((i*255)/max((uint16_t)1,NUM_I-1))); for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=CHSV((fxHue+96)%255,255,(uint8_t)((i*255)/max((uint16_t)1,NUM_V-1))); for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=CHSV((fxHue+128)%255,255,(uint8_t)((i*255)/max((uint16_t)1,NUM_E-1))); for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=CHSV((fxHue+160)%255,255,(uint8_t)((i*255)/max((uint16_t)1,NUM_R-1))); }
void newEffect21(){ static uint16_t t=0;t+=2; for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=ColorFromPalette(paletteCloud, (t+i*9)%255, qadd8(64,(sin8(t+i*7)>>1))); for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=ColorFromPalette(paletteCloud, (t+i*9+32)%255, qadd8(64,(sin8(t+i*7)>>1))); for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=ColorFromPalette(paletteCloud, (t+i*9+64)%255, qadd8(64,(sin8(t+i*7)>>1))); for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=ColorFromPalette(paletteCloud, (t+i*9+96)%255, qadd8(64,(sin8(t+i*7)>>1))); for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=ColorFromPalette(paletteCloud, (t+i*9+128)%255, qadd8(64,(sin8(t+i*7)>>1))); for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=ColorFromPalette(paletteCloud, (t+i*9+160)%255, qadd8(64,(sin8(t+i*7)>>1))); }
void newEffect22(){ static uint16_t t=0;t+=2; for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=ColorFromPalette(paletteOcean, (t+i*7)%255, qadd8(60,(sin8(t+i*9)>>1))); for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=ColorFromPalette(paletteOcean, (t+i*7+32)%255, qadd8(60,(sin8(t+i*9)>>1))); for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=ColorFromPalette(paletteOcean, (t+i*7+64)%255, qadd8(60,(sin8(t+i*9)>>1))); for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=ColorFromPalette(paletteOcean, (t+i*7+96)%255, qadd8(60,(sin8(t+i*9)>>1))); for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=ColorFromPalette(paletteOcean, (t+i*7+128)%255, qadd8(60,(sin8(t+i*9)>>1))); for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=ColorFromPalette(paletteOcean, (t+i*7+160)%255, qadd8(60,(sin8(t+i*9)>>1))); }
void newEffect23(){ static uint16_t t=0;t+=2; for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=ColorFromPalette(paletteForest, (t+i*6)%255, qadd8(58,(sin8(t+i*8)>>1))); for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=ColorFromPalette(paletteForest, (t+i*6+32)%255, qadd8(58,(sin8(t+i*8)>>1))); for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=ColorFromPalette(paletteForest, (t+i*6+64)%255, qadd8(58,(sin8(t+i*8)>>1))); for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=ColorFromPalette(paletteForest, (t+i*6+96)%255, qadd8(58,(sin8(t+i*8)>>1))); for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=ColorFromPalette(paletteForest, (t+i*6+128)%255, qadd8(58,(sin8(t+i*8)>>1))); for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=ColorFromPalette(paletteForest, (t+i*6+160)%255, qadd8(58,(sin8(t+i*8)>>1))); }
void newEffect24(){ static uint16_t t=0;t+=2; for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=ColorFromPalette(paletteSunset, (t+i*5)%255, qadd8(62,(sin8(t+i*10)>>1))); for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=ColorFromPalette(paletteSunset, (t+i*5+32)%255, qadd8(62,(sin8(t+i*10)>>1))); for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=ColorFromPalette(paletteSunset, (t+i*5+64)%255, qadd8(62,(sin8(t+i*10)>>1))); for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=ColorFromPalette(paletteSunset, (t+i*5+96)%255, qadd8(62,(sin8(t+i*10)>>1))); for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=ColorFromPalette(paletteSunset, (t+i*5+128)%255, qadd8(62,(sin8(t+i*10)>>1))); for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=ColorFromPalette(paletteSunset, (t+i*5+160)%255, qadd8(62,(sin8(t+i*10)>>1))); }
void newEffect25(){ static uint16_t t=0;t+=1; uint8_t phase=(t/25)%6; uint8_t b=qadd8(64,(sin8(t*3)>>1)); nscale8_video(ledsO,NUM_O,240); nscale8_video(ledsL,NUM_L,240); nscale8_video(ledsI,NUM_I,240); nscale8_video(ledsV,NUM_V,240); nscale8_video(ledsE,NUM_E,240); nscale8_video(ledsR,NUM_R,240); if(phase==0) for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=CHSV((fxHue+t/4)%255,255,b); if(phase==1) for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=CHSV((fxHue+32+t/4)%255,255,b); if(phase==2) for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=CHSV((fxHue+64+t/4)%255,255,b); if(phase==3) for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=CHSV((fxHue+96+t/4)%255,255,b); if(phase==4) for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=CHSV((fxHue+128+t/4)%255,255,b); if(phase==5) for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=CHSV((fxHue+160+t/4)%255,255,b); }
void newEffect26(){ static uint16_t t=0;t+=1; for(uint16_t i=0;i<NUM_O;i++){ ledsO[i].fadeToBlackBy(26);} if(random8()<8) ledsO[random8(NUM_O)]+=CHSV((fxHue+t)%255,255,220); for(uint16_t i=0;i<NUM_L;i++){ ledsL[i].fadeToBlackBy(26);} if(random8()<8) ledsL[random8(NUM_L)]+=CHSV((fxHue+t+32)%255,255,220); for(uint16_t i=0;i<NUM_I;i++){ ledsI[i].fadeToBlackBy(26);} if(random8()<8) ledsI[random8(NUM_I)]+=CHSV((fxHue+t+64)%255,255,220); for(uint16_t i=0;i<NUM_V;i++){ ledsV[i].fadeToBlackBy(26);} if(random8()<8) ledsV[random8(NUM_V)]+=CHSV((fxHue+t+96)%255,255,220); for(uint16_t i=0;i<NUM_E;i++){ ledsE[i].fadeToBlackBy(26);} if(random8()<8) ledsE[random8(NUM_E)]+=CHSV((fxHue+t+128)%255,255,220); for(uint16_t i=0;i<NUM_R;i++){ ledsR[i].fadeToBlackBy(26);} if(random8()<8) ledsR[random8(NUM_R)]+=CHSV((fxHue+t+160)%255,255,220); }
void newEffect27(){ static uint16_t t=0;t+=2; for(uint16_t i=0;i<NUM_O;i++){ ledsO[i].fadeToBlackBy(22);} ledsO[(t/5)%NUM_O]=CHSV((fxHue)%255,255,255); for(uint16_t i=0;i<NUM_L;i++){ ledsL[i].fadeToBlackBy(22);} ledsL[(t/5)%NUM_L]=CHSV((fxHue+32)%255,255,255); for(uint16_t i=0;i<NUM_I;i++){ ledsI[i].fadeToBlackBy(22);} ledsI[(t/5)%NUM_I]=CHSV((fxHue+64)%255,255,255); for(uint16_t i=0;i<NUM_V;i++){ ledsV[i].fadeToBlackBy(22);} ledsV[(t/5)%NUM_V]=CHSV((fxHue+96)%255,255,255); for(uint16_t i=0;i<NUM_E;i++){ ledsE[i].fadeToBlackBy(22);} ledsE[(t/5)%NUM_E]=CHSV((fxHue+128)%255,255,255); for(uint16_t i=0;i<NUM_R;i++){ ledsR[i].fadeToBlackBy(22);} ledsR[(t/5)%NUM_R]=CHSV((fxHue+160)%255,255,255); }
void newEffect28(){ static uint16_t t=0;t+=2; for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=CHSV((fxHue+i*8)%255,255,qadd8(56,(sin8(t+i*12)>>1))); for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=CHSV((fxHue+20+i*8)%255,255,qadd8(56,(sin8(t+i*12)>>1))); for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=CHSV((fxHue+40+i*8)%255,255,qadd8(56,(sin8(t+i*12)>>1))); for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=CHSV((fxHue+60+i*8)%255,255,qadd8(56,(sin8(t+i*12)>>1))); for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=CHSV((fxHue+80+i*8)%255,255,qadd8(56,(sin8(t+i*12)>>1))); for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=CHSV((fxHue+100+i*8)%255,255,qadd8(56,(sin8(t+i*12)>>1))); }
void newEffect29(){ static uint16_t t=0;t+=2; for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=CHSV((t/3)%255,255,qadd8(60,(sin8(t+i*9)>>1))); for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=CHSV(((t/3)+32)%255,255,qadd8(60,(sin8(t+i*9)>>1))); for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=CHSV(((t/3)+64)%255,255,qadd8(60,(sin8(t+i*9)>>1))); for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=CHSV(((t/3)+96)%255,255,qadd8(60,(sin8(t+i*9)>>1))); for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=CHSV(((t/3)+128)%255,255,qadd8(60,(sin8(t+i*9)>>1))); for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=CHSV(((t/3)+160)%255,255,qadd8(60,(sin8(t+i*9)>>1))); }
void newEffect30(){ static uint16_t t=0;t+=1; for(uint16_t i=0;i<NUM_O;i++){ uint8_t b=qadd8(48,(inoise8(i*10,t)>>2)); ledsO[i]=CHSV((fxHue+i*6)%255,255,b);} for(uint16_t i=0;i<NUM_L;i++){ uint8_t b=qadd8(48,(inoise8(i*10,t+400)>>2)); ledsL[i]=CHSV((fxHue+24+i*6)%255,255,b);} for(uint16_t i=0;i<NUM_I;i++){ uint8_t b=qadd8(48,(inoise8(i*10,t+800)>>2)); ledsI[i]=CHSV((fxHue+48+i*6)%255,255,b);} for(uint16_t i=0;i<NUM_V;i++){ uint8_t b=qadd8(48,(inoise8(i*10,t+1200)>>2)); ledsV[i]=CHSV((fxHue+72+i*6)%255,255,b);} for(uint16_t i=0;i<NUM_E;i++){ uint8_t b=qadd8(48,(inoise8(i*10,t+1600)>>2)); ledsE[i]=CHSV((fxHue+96+i*6)%255,255,b);} for(uint16_t i=0;i<NUM_R;i++){ uint8_t b=qadd8(48,(inoise8(i*10,t+2000)>>2)); ledsR[i]=CHSV((fxHue+120+i*6)%255,255,b);} }
#endif // Ende neue Originaleffekte

// Kompakte Engine mit geteiltem Code
void renderHueFlow(uint8_t baseOffset, uint8_t hueStep, uint8_t sinStep, uint8_t brightBase){ gTime+=2; for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=CHSV((fxHue+baseOffset+i*hueStep)%255,255,qadd8(brightBase,(sin8(gTime+i*sinStep)>>1))); for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=CHSV((fxHue+baseOffset+32+i*hueStep)%255,255,qadd8(brightBase,(sin8(gTime+i*sinStep)>>1))); for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=CHSV((fxHue+baseOffset+64+i*hueStep)%255,255,qadd8(brightBase,(sin8(gTime+i*sinStep)>>1))); for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=CHSV((fxHue+baseOffset+96+i*hueStep)%255,255,qadd8(brightBase,(sin8(gTime+i*sinStep)>>1))); for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=CHSV((fxHue+baseOffset+128+i*hueStep)%255,255,qadd8(brightBase,(sin8(gTime+i*sinStep)>>1))); for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=CHSV((fxHue+baseOffset+160+i*hueStep)%255,255,qadd8(brightBase,(sin8(gTime+i*sinStep)>>1))); }
void renderTwinkle(uint8_t hueOffset, uint8_t chance, uint8_t fadeBy){ gTime+=1; for(uint16_t i=0;i<NUM_O;i++) ledsO[i].fadeToBlackBy(fadeBy); if(random8()<chance) ledsO[random8(NUM_O)]=CHSV((fxHue+gTime+hueOffset)%255,255,230); for(uint16_t i=0;i<NUM_L;i++) ledsL[i].fadeToBlackBy(fadeBy); if(random8()<chance) ledsL[random8(NUM_L)]=CHSV((fxHue+gTime+hueOffset+32)%255,255,230); for(uint16_t i=0;i<NUM_I;i++) ledsI[i].fadeToBlackBy(fadeBy); if(random8()<chance) ledsI[random8(NUM_I)]=CHSV((fxHue+gTime+hueOffset+64)%255,255,230); for(uint16_t i=0;i<NUM_V;i++) ledsV[i].fadeToBlackBy(fadeBy); if(random8()<chance) ledsV[random8(NUM_V)]=CHSV((fxHue+gTime+hueOffset+96)%255,255,230); for(uint16_t i=0;i<NUM_E;i++) ledsE[i].fadeToBlackBy(fadeBy); if(random8()<chance) ledsE[random8(NUM_E)]=CHSV((fxHue+gTime+hueOffset+128)%255,255,230); for(uint16_t i=0;i<NUM_R;i++) ledsR[i].fadeToBlackBy(fadeBy); if(random8()<chance) ledsR[random8(NUM_R)]=CHSV((fxHue+gTime+hueOffset+160)%255,255,230); }
void renderComet(uint8_t fadeBy, uint8_t speedDiv){ gTime+=1; for(uint16_t i=0;i<NUM_O;i++){ ledsO[i].fadeToBlackBy(fadeBy);} ledsO[(gTime/speedDiv)%max((uint16_t)1,NUM_O)]=CHSV((fxHue)%255,255,255); for(uint16_t i=0;i<NUM_L;i++){ ledsL[i].fadeToBlackBy(fadeBy);} ledsL[(gTime/speedDiv)%max((uint16_t)1,NUM_L)]=CHSV((fxHue+32)%255,255,255); for(uint16_t i=0;i<NUM_I;i++){ ledsI[i].fadeToBlackBy(fadeBy);} ledsI[(gTime/speedDiv)%max((uint16_t)1,NUM_I)]=CHSV((fxHue+64)%255,255,255); for(uint16_t i=0;i<NUM_V;i++){ ledsV[i].fadeToBlackBy(fadeBy);} ledsV[(gTime/speedDiv)%max((uint16_t)1,NUM_V)]=CHSV((fxHue+96)%255,255,255); for(uint16_t i=0;i<NUM_E;i++){ ledsE[i].fadeToBlackBy(fadeBy);} ledsE[(gTime/speedDiv)%max((uint16_t)1,NUM_E)]=CHSV((fxHue+128)%255,255,255); for(uint16_t i=0;i<NUM_R;i++){ ledsR[i].fadeToBlackBy(fadeBy);} ledsR[(gTime/speedDiv)%max((uint16_t)1,NUM_R)]=CHSV((fxHue+160)%255,255,255); }
void renderPaletteScroll(const CRGBPalette16 &pal, uint8_t step){ gTime+=2; for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=ColorFromPalette(pal,(gTime+i*step)%255,qadd8(60,(sin8(gTime+i*9)>>1))); for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=ColorFromPalette(pal,(gTime+i*step+32)%255,qadd8(60,(sin8(gTime+i*9)>>1))); for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=ColorFromPalette(pal,(gTime+i*step+64)%255,qadd8(60,(sin8(gTime+i*9)>>1))); for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=ColorFromPalette(pal,(gTime+i*step+96)%255,qadd8(60,(sin8(gTime+i*9)>>1))); for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=ColorFromPalette(pal,(gTime+i*step+128)%255,qadd8(60,(sin8(gTime+i*9)>>1))); for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=ColorFromPalette(pal,(gTime+i*step+160)%255,qadd8(60,(sin8(gTime+i*9)>>1))); }
void renderPhaseLetters(uint8_t cycleDiv){ gTime+=1; uint8_t phase=(gTime/cycleDiv)%6; uint8_t b=qadd8(64,(sin8(gTime*3)>>1)); nscale8_video(ledsO,NUM_O,240); nscale8_video(ledsL,NUM_L,240); nscale8_video(ledsI,NUM_I,240); nscale8_video(ledsV,NUM_V,240); nscale8_video(ledsE,NUM_E,240); nscale8_video(ledsR,NUM_R,240); if(phase==0) for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=CHSV((fxHue+gTime/4)%255,255,b); if(phase==1) for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=CHSV((fxHue+32+gTime/4)%255,255,b); if(phase==2) for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=CHSV((fxHue+64+gTime/4)%255,255,b); if(phase==3) for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=CHSV((fxHue+96+gTime/4)%255,255,b); if(phase==4) for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=CHSV((fxHue+128+gTime/4)%255,255,b); if(phase==5) for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=CHSV((fxHue+160+gTime/4)%255,255,b); }
void renderGradient(uint8_t baseOffset){ gTime+=2; for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=CHSV((fxHue+baseOffset)%255,255,(uint8_t)((i*255)/max((uint16_t)1,NUM_O-1))); for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=CHSV((fxHue+baseOffset+32)%255,255,(uint8_t)((i*255)/max((uint16_t)1,NUM_L-1))); for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=CHSV((fxHue+baseOffset+64)%255,255,(uint8_t)((i*255)/max((uint16_t)1,NUM_I-1))); for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=CHSV((fxHue+baseOffset+96)%255,255,(uint8_t)((i*255)/max((uint16_t)1,NUM_V-1))); for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=CHSV((fxHue+baseOffset+128)%255,255,(uint8_t)((i*255)/max((uint16_t)1,NUM_E-1))); for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=CHSV((fxHue+baseOffset+160)%255,255,(uint8_t)((i*255)/max((uint16_t)1,NUM_R-1))); }

// Zusätzliche Muster für bessere Unterscheidung
void renderOpposedFlow(uint8_t hueStep, uint8_t sinStep, uint8_t brightBase){ gTime+=2; for(uint16_t i=0;i<NUM_O;i++) ledsO[mapIndex(i,NUM_O,REV_O)]=CHSV((fxHue+i*hueStep)%255,255,qadd8(brightBase,(sin8(gTime+i*sinStep)>>1))); for(uint16_t i=0;i<NUM_L;i++) ledsL[mapIndex(i,NUM_L,REV_L)]=CHSV((fxHue+32+i*hueStep)%255,255,qadd8(brightBase,(sin8(gTime+i*sinStep)>>1))); for(uint16_t i=0;i<NUM_I;i++) ledsI[mapIndex(i,NUM_I,REV_I)]=CHSV((fxHue+64+i*hueStep)%255,255,qadd8(brightBase,(sin8(gTime+i*sinStep)>>1))); for(uint16_t i=0;i<NUM_V;i++) ledsV[mapIndex(i,NUM_V,REV_V)]=CHSV((fxHue+96+i*hueStep)%255,255,qadd8(brightBase,(sin8(gTime+i*sinStep)>>1))); for(uint16_t i=0;i<NUM_E;i++) ledsE[mapIndex(i,NUM_E,REV_E)]=CHSV((fxHue+128+i*hueStep)%255,255,qadd8(brightBase,(sin8(gTime+i*sinStep)>>1))); for(uint16_t i=0;i<NUM_R;i++) ledsR[mapIndex(i,NUM_R,REV_R)]=CHSV((fxHue+160+i*hueStep)%255,255,qadd8(brightBase,(sin8(gTime+i*sinStep)>>1))); }
void renderEvenOddTwoTone(uint8_t hueAOff,uint8_t hueBOff,uint8_t sinStep,uint8_t brightBase){ gTime+=2; for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=CHSV((fxHue+( (i&1)?hueBOff:hueAOff ))%255,255,qadd8(brightBase,(sin8(gTime+i*sinStep)>>1))); for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=CHSV((fxHue+32+( (i&1)?hueBOff:hueAOff ))%255,255,qadd8(brightBase,(sin8(gTime+i*sinStep)>>1))); for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=CHSV((fxHue+64+( (i&1)?hueBOff:hueAOff ))%255,255,qadd8(brightBase,(sin8(gTime+i*sinStep)>>1))); for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=CHSV((fxHue+96+( (i&1)?hueBOff:hueAOff ))%255,255,qadd8(brightBase,(sin8(gTime+i*sinStep)>>1))); for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=CHSV((fxHue+128+( (i&1)?hueBOff:hueAOff ))%255,255,qadd8(brightBase,(sin8(gTime+i*sinStep)>>1))); for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=CHSV((fxHue+160+( (i&1)?hueBOff:hueAOff ))%255,255,qadd8(brightBase,(sin8(gTime+i*sinStep)>>1))); }
void renderNoiseHue(uint8_t hueStep,uint8_t timeMul,uint8_t brightBase){ gTime+=1; for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=CHSV((fxHue+i*hueStep)%255,255,qadd8(brightBase,(inoise8(i*12,gTime*timeMul)>>2))); for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=CHSV((fxHue+24+i*hueStep)%255,255,qadd8(brightBase,(inoise8(i*12,(gTime*timeMul)+400)>>2))); for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=CHSV((fxHue+48+i*hueStep)%255,255,qadd8(brightBase,(inoise8(i*12,(gTime*timeMul)+800)>>2))); for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=CHSV((fxHue+72+i*hueStep)%255,255,qadd8(brightBase,(inoise8(i*12,(gTime*timeMul)+1200)>>2))); for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=CHSV((fxHue+96+i*hueStep)%255,255,qadd8(brightBase,(inoise8(i*12,(gTime*timeMul)+1600)>>2))); for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=CHSV((fxHue+120+i*hueStep)%255,255,qadd8(brightBase,(inoise8(i*12,(gTime*timeMul)+2000)>>2))); }
void renderPairPulse(uint8_t cycleDiv){ gTime+=1; uint8_t phase=(gTime/cycleDiv)%3; uint8_t b=qadd8(64,(sin8(gTime*3)>>1)); nscale8_video(ledsO,NUM_O,240); nscale8_video(ledsL,NUM_L,240); nscale8_video(ledsI,NUM_I,240); nscale8_video(ledsV,NUM_V,240); nscale8_video(ledsE,NUM_E,240); nscale8_video(ledsR,NUM_R,240); if(phase==0){ for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=CHSV((fxHue+gTime/5)%255,255,b); for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=CHSV((fxHue+32+gTime/5)%255,255,b);} else if(phase==1){ for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=CHSV((fxHue+64+gTime/5)%255,255,b); for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=CHSV((fxHue+96+gTime/5)%255,255,b);} else { for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=CHSV((fxHue+128+gTime/5)%255,255,b); for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=CHSV((fxHue+160+gTime/5)%255,255,b);} }
void renderCometHueShift(uint8_t fadeBy,uint8_t speedDiv,uint8_t hueStep){ gTime+=1; for(uint16_t i=0;i<NUM_O;i++){ ledsO[i].fadeToBlackBy(fadeBy);} ledsO[(gTime/speedDiv)%max((uint16_t)1,NUM_O)]=CHSV((fxHue)%255,255,255); for(uint16_t i=0;i<NUM_L;i++){ ledsL[i].fadeToBlackBy(fadeBy);} ledsL[(gTime/speedDiv)%max((uint16_t)1,NUM_L)]=CHSV((fxHue+32+hueStep)%255,255,255); for(uint16_t i=0;i<NUM_I;i++){ ledsI[i].fadeToBlackBy(fadeBy);} ledsI[(gTime/speedDiv)%max((uint16_t)1,NUM_I)]=CHSV((fxHue+64+2*hueStep)%255,255,255); for(uint16_t i=0;i<NUM_V;i++){ ledsV[i].fadeToBlackBy(fadeBy);} ledsV[(gTime/speedDiv)%max((uint16_t)1,NUM_V)]=CHSV((fxHue+96+3*hueStep)%255,255,255); for(uint16_t i=0;i<NUM_E;i++){ ledsE[i].fadeToBlackBy(fadeBy);} ledsE[(gTime/speedDiv)%max((uint16_t)1,NUM_E)]=CHSV((fxHue+128+4*hueStep)%255,255,255); for(uint16_t i=0;i<NUM_R;i++){ ledsR[i].fadeToBlackBy(fadeBy);} ledsR[(gTime/speedDiv)%max((uint16_t)1,NUM_R)]=CHSV((fxHue+160+5*hueStep)%255,255,255); }

// RGB-spezifische Muster
void renderRGBStripe(uint8_t stripeShift, uint8_t brightBase){ gTime+=2; auto modB=[&](uint16_t idx){ return qadd8(brightBase,(sin8(gTime+idx*9)>>1));}; for(uint16_t i=0;i<NUM_O;i++){ uint8_t m=(i+stripeShift)%3; ledsO[i]=CRGB(m==0?modB(i):0, m==1?modB(i):0, m==2?modB(i):0);} for(uint16_t i=0;i<NUM_L;i++){ uint8_t m=(i+stripeShift+1)%3; ledsL[i]=CRGB(m==0?modB(i):0, m==1?modB(i):0, m==2?modB(i):0);} for(uint16_t i=0;i<NUM_I;i++){ uint8_t m=(i+stripeShift+2)%3; ledsI[i]=CRGB(m==0?modB(i):0, m==1?modB(i):0, m==2?modB(i):0);} for(uint16_t i=0;i<NUM_V;i++){ uint8_t m=(i+stripeShift)%3; ledsV[i]=CRGB(m==0?modB(i):0, m==1?modB(i):0, m==2?modB(i):0);} for(uint16_t i=0;i<NUM_E;i++){ uint8_t m=(i+stripeShift+1)%3; ledsE[i]=CRGB(m==0?modB(i):0, m==1?modB(i):0, m==2?modB(i):0);} for(uint16_t i=0;i<NUM_R;i++){ uint8_t m=(i+stripeShift+2)%3; ledsR[i]=CRGB(m==0?modB(i):0, m==1?modB(i):0, m==2?modB(i):0);} }
void renderRGBWave(uint8_t phaseStep, uint8_t scale){ gTime+=2; auto ch=[&](uint16_t i,uint8_t off){ return scale? qadd8(32,(sin8(gTime+i*phaseStep+off)>>1)) : (sin8(gTime+i*phaseStep+off));}; for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=CRGB(ch(i,0), ch(i,85), ch(i,170)); for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=CRGB(ch(i,30), ch(i,115), ch(i,200)); for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=CRGB(ch(i,60), ch(i,145), ch(i,230)); for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=CRGB(ch(i,15), ch(i,100), ch(i,185)); for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=CRGB(ch(i,45), ch(i,130), ch(i,215)); for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=CRGB(ch(i,75), ch(i,160), ch(i,245)); }
void renderRGBComet(uint8_t fadeBy,uint8_t speedDiv){ gTime+=1; for(uint16_t i=0;i<NUM_O;i++){ ledsO[i].fadeToBlackBy(fadeBy);} ledsO[(gTime/speedDiv)%max((uint16_t)1,NUM_O)]=CRGB(255,0,0); for(uint16_t i=0;i<NUM_L;i++){ ledsL[i].fadeToBlackBy(fadeBy);} ledsL[(gTime/speedDiv)%max((uint16_t)1,NUM_L)]=CRGB(0,255,0); for(uint16_t i=0;i<NUM_I;i++){ ledsI[i].fadeToBlackBy(fadeBy);} ledsI[(gTime/speedDiv)%max((uint16_t)1,NUM_I)]=CRGB(0,0,255); for(uint16_t i=0;i<NUM_V;i++){ ledsV[i].fadeToBlackBy(fadeBy);} ledsV[(gTime/speedDiv)%max((uint16_t)1,NUM_V)]=CRGB(255,255,0); for(uint16_t i=0;i<NUM_E;i++){ ledsE[i].fadeToBlackBy(fadeBy);} ledsE[(gTime/speedDiv)%max((uint16_t)1,NUM_E)]=CRGB(0,255,255); for(uint16_t i=0;i<NUM_R;i++){ ledsR[i].fadeToBlackBy(fadeBy);} ledsR[(gTime/speedDiv)%max((uint16_t)1,NUM_R)]=CRGB(255,0,255); }
void renderRGBShiftLetters(uint8_t cycleDiv){ gTime+=1; uint8_t phase=(gTime/cycleDiv)%6; uint8_t b=qadd8(64,(sin8(gTime*3)>>1)); auto col=[&](uint8_t c){ switch(c){ case 0: return CRGB(b,0,0); case 1: return CRGB(0,b,0); case 2: return CRGB(0,0,b); case 3: return CRGB(b,b,0); case 4: return CRGB(0,b,b); default: return CRGB(b,0,b);} }; for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=col((phase+0)%6); for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=col((phase+1)%6); for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=col((phase+2)%6); for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=col((phase+3)%6); for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=col((phase+4)%6); for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=col((phase+5)%6); }

// Weitere eindeutige Muster
void renderMirrorCenter(uint8_t brightBase){ gTime+=2; auto mirror=[&](CRGB *arr,uint16_t n,uint8_t hueOff){ int16_t mid=(int16_t)(n-1)/2; for(int16_t i=0;i<n;i++){ int16_t d = i - mid; if(d<0) d = -d; uint8_t b = qadd8(brightBase,(sin8(gTime + d*14)>>1)); arr[i]=CHSV((fxHue+hueOff)%255,255,b);} }; mirror(ledsO,NUM_O,0); mirror(ledsL,NUM_L,32); mirror(ledsI,NUM_I,64); mirror(ledsV,NUM_V,96); mirror(ledsE,NUM_E,128); mirror(ledsR,NUM_R,160); }
void renderAlternateDirection(uint8_t hueStep,uint8_t sinStep,uint8_t brightBase){ gTime+=2; for(uint16_t i=0;i<NUM_O;i++) ledsO[mapIndex(i,NUM_O,!REV_O)]=CHSV((fxHue+i*hueStep)%255,255,qadd8(brightBase,(sin8(gTime+i*sinStep)>>1))); for(uint16_t i=0;i<NUM_L;i++) ledsL[mapIndex(i,NUM_L,REV_L)]=CHSV((fxHue+32+i*hueStep)%255,255,qadd8(brightBase,(sin8(gTime+i*sinStep)>>1))); for(uint16_t i=0;i<NUM_I;i++) ledsI[mapIndex(i,NUM_I,!REV_I)]=CHSV((fxHue+64+i*hueStep)%255,255,qadd8(brightBase,(sin8(gTime+i*sinStep)>>1))); for(uint16_t i=0;i<NUM_V;i++) ledsV[mapIndex(i,NUM_V,REV_V)]=CHSV((fxHue+96+i*hueStep)%255,255,qadd8(brightBase,(sin8(gTime+i*sinStep)>>1))); for(uint16_t i=0;i<NUM_E;i++) ledsE[mapIndex(i,NUM_E,!REV_E)]=CHSV((fxHue+128+i*hueStep)%255,255,qadd8(brightBase,(sin8(gTime+i*sinStep)>>1))); for(uint16_t i=0;i<NUM_R;i++) ledsR[mapIndex(i,NUM_R,REV_R)]=CHSV((fxHue+160+i*hueStep)%255,255,qadd8(brightBase,(sin8(gTime+i*sinStep)>>1))); }
void renderDiagShift(uint8_t step){ gTime+=2; for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=CHSV((fxHue + i*step)%255,255,qadd8(56,(sin8(gTime+i*9)>>1))); for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=CHSV((fxHue + 16 + i*step)%255,255,qadd8(56,(sin8(gTime+i*9)>>1))); for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=CHSV((fxHue + 32 + i*step)%255,255,qadd8(56,(sin8(gTime+i*9)>>1))); for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=CHSV((fxHue + 48 + i*step)%255,255,qadd8(56,(sin8(gTime+i*9)>>1))); for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=CHSV((fxHue + 64 + i*step)%255,255,qadd8(56,(sin8(gTime+i*9)>>1))); for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=CHSV((fxHue + 80 + i*step)%255,255,qadd8(56,(sin8(gTime+i*9)>>1))); }
void renderPaletteMorph(const CRGBPalette16 &A,const CRGBPalette16 &B,uint8_t step){ gTime+=2; uint8_t amt = sin8(gTime); for(uint16_t i=0;i<NUM_O;i++){ CRGB a=ColorFromPalette(A,(gTime+i*step)%255, qadd8(60,(sin8(gTime+i*9)>>1))); CRGB b=ColorFromPalette(B,(gTime+i*step)%255, qadd8(60,(sin8(gTime+i*9)>>1))); ledsO[i]=blend(a,b,amt);} for(uint16_t i=0;i<NUM_L;i++){ CRGB a=ColorFromPalette(A,(gTime+i*step+32)%255, qadd8(60,(sin8(gTime+i*9)>>1))); CRGB b=ColorFromPalette(B,(gTime+i*step+32)%255, qadd8(60,(sin8(gTime+i*9)>>1))); ledsL[i]=blend(a,b,amt);} for(uint16_t i=0;i<NUM_I;i++){ CRGB a=ColorFromPalette(A,(gTime+i*step+64)%255, qadd8(60,(sin8(gTime+i*9)>>1))); CRGB b=ColorFromPalette(B,(gTime+i*step+64)%255, qadd8(60,(sin8(gTime+i*9)>>1))); ledsI[i]=blend(a,b,amt);} for(uint16_t i=0;i<NUM_V;i++){ CRGB a=ColorFromPalette(A,(gTime+i*step+96)%255, qadd8(60,(sin8(gTime+i*9)>>1))); CRGB b=ColorFromPalette(B,(gTime+i*step+96)%255, qadd8(60,(sin8(gTime+i*9)>>1))); ledsV[i]=blend(a,b,amt);} for(uint16_t i=0;i<NUM_E;i++){ CRGB a=ColorFromPalette(A,(gTime+i*step+128)%255, qadd8(60,(sin8(gTime+i*9)>>1))); CRGB b=ColorFromPalette(B,(gTime+i*step+128)%255, qadd8(60,(sin8(gTime+i*9)>>1))); ledsE[i]=blend(a,b,amt);} for(uint16_t i=0;i<NUM_R;i++){ CRGB a=ColorFromPalette(A,(gTime+i*step+160)%255, qadd8(60,(sin8(gTime+i*9)>>1))); CRGB b=ColorFromPalette(B,(gTime+i*step+160)%255, qadd8(60,(sin8(gTime+i*9)>>1))); ledsR[i]=blend(a,b,amt);} }
void renderBeatPulse(uint8_t freq){ gTime+=1; uint8_t b=qadd8(52,(sin8(gTime*freq)>>1)); for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=CHSV((fxHue)%255,255,b); for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=CHSV((fxHue+24)%255,255,b); for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=CHSV((fxHue+48)%255,255,b); for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=CHSV((fxHue+72)%255,255,b); for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=CHSV((fxHue+96)%255,255,b); for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=CHSV((fxHue+120)%255,255,b); }
void renderTrailRainbow(uint8_t fadeBy,uint8_t speedDiv){ gTime+=1; for(uint16_t i=0;i<NUM_O;i++){ ledsO[i].fadeToBlackBy(fadeBy);} ledsO[(gTime/speedDiv)%max((uint16_t)1,NUM_O)]=CHSV((fxHue+gTime)%255,255,255); for(uint16_t i=0;i<NUM_L;i++){ ledsL[i].fadeToBlackBy(fadeBy);} ledsL[(gTime/speedDiv)%max((uint16_t)1,NUM_L)]=CHSV((fxHue+gTime+32)%255,255,255); for(uint16_t i=0;i<NUM_I;i++){ ledsI[i].fadeToBlackBy(fadeBy);} ledsI[(gTime/speedDiv)%max((uint16_t)1,NUM_I)]=CHSV((fxHue+gTime+64)%255,255,255); for(uint16_t i=0;i<NUM_V;i++){ ledsV[i].fadeToBlackBy(fadeBy);} ledsV[(gTime/speedDiv)%max((uint16_t)1,NUM_V)]=CHSV((fxHue+gTime+96)%255,255,255); for(uint16_t i=0;i<NUM_E;i++){ ledsE[i].fadeToBlackBy(fadeBy);} ledsE[(gTime/speedDiv)%max((uint16_t)1,NUM_E)]=CHSV((fxHue+gTime+128)%255,255,255); for(uint16_t i=0;i<NUM_R;i++){ ledsR[i].fadeToBlackBy(fadeBy);} ledsR[(gTime/speedDiv)%max((uint16_t)1,NUM_R)]=CHSV((fxHue+gTime+160)%255,255,255); }
void renderSparkleCluster(uint8_t fadeBy,uint8_t chance){ gTime+=1; for(uint16_t i=0;i<NUM_O;i++) ledsO[i].fadeToBlackBy(fadeBy); if(random8()<chance){ uint16_t k=random8(NUM_O); ledsO[k]=CHSV((fxHue)%255,255,230); if(k>0) ledsO[k-1]=CHSV((fxHue)%255,255,180); if(k+1<NUM_O) ledsO[k+1]=CHSV((fxHue)%255,255,180);} for(uint16_t i=0;i<NUM_L;i++) ledsL[i].fadeToBlackBy(fadeBy); if(random8()<chance){ uint16_t k=random8(NUM_L); ledsL[k]=CHSV((fxHue+32)%255,255,230); if(k>0) ledsL[k-1]=CHSV((fxHue+32)%255,255,180); if(k+1<NUM_L) ledsL[k+1]=CHSV((fxHue+32)%255,255,180);} for(uint16_t i=0;i<NUM_I;i++) ledsI[i].fadeToBlackBy(fadeBy); if(random8()<chance){ uint16_t k=random8(NUM_I); ledsI[k]=CHSV((fxHue+64)%255,255,230); if(k>0) ledsI[k-1]=CHSV((fxHue+64)%255,255,180); if(k+1<NUM_I) ledsI[k+1]=CHSV((fxHue+64)%255,255,180);} for(uint16_t i=0;i<NUM_V;i++) ledsV[i].fadeToBlackBy(fadeBy); if(random8()<chance){ uint16_t k=random8(NUM_V); ledsV[k]=CHSV((fxHue+96)%255,255,230); if(k>0) ledsV[k-1]=CHSV((fxHue+96)%255,255,180); if(k+1<NUM_V) ledsV[k+1]=CHSV((fxHue+96)%255,255,180);} for(uint16_t i=0;i<NUM_E;i++) ledsE[i].fadeToBlackBy(fadeBy); if(random8()<chance){ uint16_t k=random8(NUM_E); ledsE[k]=CHSV((fxHue+128)%255,255,230); if(k>0) ledsE[k-1]=CHSV((fxHue+128)%255,255,180); if(k+1<NUM_E) ledsE[k+1]=CHSV((fxHue+128)%255,255,180);} for(uint16_t i=0;i<NUM_R;i++) ledsR[i].fadeToBlackBy(fadeBy); if(random8()<chance){ uint16_t k=random8(NUM_R); ledsR[k]=CHSV((fxHue+160)%255,255,230); if(k>0) ledsR[k-1]=CHSV((fxHue+160)%255,255,180); if(k+1<NUM_R) ledsR[k+1]=CHSV((fxHue+160)%255,255,180);} }

// Neue Muster gegen Dopplungen
void renderPingPongPerLetter(uint8_t fadeBy,uint8_t speedMul){ gTime+=1; auto pos=[&](uint16_t n,uint8_t off){ return (uint16_t)((sin8(gTime*speedMul+off) * (n-1))/255); }; for(uint16_t i=0;i<NUM_O;i++) ledsO[i].fadeToBlackBy(fadeBy); ledsO[pos(NUM_O,0)]=CHSV((fxHue)%255,255,255); for(uint16_t i=0;i<NUM_L;i++) ledsL[i].fadeToBlackBy(fadeBy); ledsL[pos(NUM_L,32)]=CHSV((fxHue+32)%255,255,255); for(uint16_t i=0;i<NUM_I;i++) ledsI[i].fadeToBlackBy(fadeBy); ledsI[pos(NUM_I,64)]=CHSV((fxHue+64)%255,255,255); for(uint16_t i=0;i<NUM_V;i++) ledsV[i].fadeToBlackBy(fadeBy); ledsV[pos(NUM_V,96)]=CHSV((fxHue+96)%255,255,255); for(uint16_t i=0;i<NUM_E;i++) ledsE[i].fadeToBlackBy(fadeBy); ledsE[pos(NUM_E,128)]=CHSV((fxHue+128)%255,255,255); for(uint16_t i=0;i<NUM_R;i++) ledsR[i].fadeToBlackBy(fadeBy); ledsR[pos(NUM_R,160)]=CHSV((fxHue+160)%255,255,255); }
void renderRotateLetters(uint8_t cycleDiv,uint8_t fadeBy){ gTime+=1; uint8_t phase=(gTime/cycleDiv)%6; nscale8_video(ledsO,NUM_O,255-fadeBy); nscale8_video(ledsL,NUM_L,255-fadeBy); nscale8_video(ledsI,NUM_I,255-fadeBy); nscale8_video(ledsV,NUM_V,255-fadeBy); nscale8_video(ledsE,NUM_E,255-fadeBy); nscale8_video(ledsR,NUM_R,255-fadeBy); auto fill=[&](CRGB* arr,uint16_t n,uint8_t h){ for(uint16_t i=0;i<n;i++) arr[i]=CHSV(h+i*4,255,qadd8(60,(sin8(gTime+i*9)>>1))); }; if(phase==0) fill(ledsO,NUM_O,fxHue); else if(phase==1) fill(ledsL,NUM_L,fxHue+32); else if(phase==2) fill(ledsI,NUM_I,fxHue+64); else if(phase==3) fill(ledsV,NUM_V,fxHue+96); else if(phase==4) fill(ledsE,NUM_E,fxHue+128); else fill(ledsR,NUM_R,fxHue+160); }
void renderSegmentStrobe(uint8_t period,uint8_t brightBase){ gTime+=2; uint8_t on=(gTime/period)%2; auto apply=[&](CRGB* arr,uint16_t n,uint8_t h){ for(uint16_t i=0;i<n;i++){ uint8_t b=qadd8(brightBase,(sin8(gTime+i*7)>>1)); if(((i&1)==on)) arr[i]=CHSV(h,255,b); else arr[i].fadeToBlackBy(40);} }; apply(ledsO,NUM_O,fxHue); apply(ledsL,NUM_L,fxHue+32); apply(ledsI,NUM_I,fxHue+64); apply(ledsV,NUM_V,fxHue+96); apply(ledsE,NUM_E,fxHue+128); apply(ledsR,NUM_R,fxHue+160); }
// removed: renderHueRates (ersetzt durch renderPaletteScroll zur Reduktion der Flashgröße)
void renderNoiseSpark(uint8_t fadeBy,uint8_t threshold){ gTime+=2; auto spark=[&](CRGB* arr,uint16_t n,uint8_t hOff){ for(uint16_t i=0;i<n;i++){ arr[i].fadeToBlackBy(fadeBy); uint8_t nv=inoise8(i*20,gTime*3); if(nv>threshold) arr[i]=CHSV((fxHue+hOff)%255,255,qadd8(52,(nv>>2))); }}; spark(ledsO,NUM_O,0); spark(ledsL,NUM_L,32); spark(ledsI,NUM_I,64); spark(ledsV,NUM_V,96); spark(ledsE,NUM_E,128); spark(ledsR,NUM_R,160); }

// Neuer Effekt: Zickzack-Chase mit Farboffset
void renderZigzagChase(uint8_t speedDiv, uint8_t fadeBy){ gTime+=1; // O, I, E gegenläufig
  for(uint16_t i=0;i<NUM_O;i++) ledsO[i].fadeToBlackBy(fadeBy);
  for(uint16_t i=0;i<NUM_L;i++) ledsL[i].fadeToBlackBy(fadeBy);
  for(uint16_t i=0;i<NUM_I;i++) ledsI[i].fadeToBlackBy(fadeBy);
  for(uint16_t i=0;i<NUM_V;i++) ledsV[i].fadeToBlackBy(fadeBy);
  for(uint16_t i=0;i<NUM_E;i++) ledsE[i].fadeToBlackBy(fadeBy);
  for(uint16_t i=0;i<NUM_R;i++) ledsR[i].fadeToBlackBy(fadeBy);
  uint16_t hO=(gTime/speedDiv)%max((uint16_t)1,NUM_O); ledsO[mapIndex(hO,NUM_O,REV_O)]=CHSV((fxHue)%255,255,255);
  uint16_t hL=(gTime/speedDiv)%max((uint16_t)1,NUM_L); ledsL[mapIndex(hL,NUM_L,!REV_L)]=CHSV((fxHue+32)%255,255,255);
  uint16_t hI=(gTime/speedDiv)%max((uint16_t)1,NUM_I); ledsI[mapIndex(hI,NUM_I,REV_I)]=CHSV((fxHue+64)%255,255,255);
  uint16_t hV=(gTime/speedDiv)%max((uint16_t)1,NUM_V); ledsV[mapIndex(hV,NUM_V,!REV_V)]=CHSV((fxHue+96)%255,255,255);
  uint16_t hE=(gTime/speedDiv)%max((uint16_t)1,NUM_E); ledsE[mapIndex(hE,NUM_E,REV_E)]=CHSV((fxHue+128)%255,255,255);
  uint16_t hR=(gTime/speedDiv)%max((uint16_t)1,NUM_R); ledsR[mapIndex(hR,NUM_R,!REV_R)]=CHSV((fxHue+160)%255,255,255);
}

// Universelle Sternen-Twinkle-/Drift-/Trail-Animationen
void renderStars(uint8_t mode, uint8_t fadeBy, uint8_t chance, uint8_t speedDiv){
  gTime+=1;
  auto apply=[&](CRGB* arr,uint16_t n,uint8_t hOff){
    if(n==0) return;
    for(uint16_t i=0;i<n;i++) arr[i].fadeToBlackBy(fadeBy);
    uint8_t seed = (hOff>>5)*7; // 0,7,14,21,28,35 je Buchstabe
    switch(mode){
      case 0: // Twinkle: zufällige Sterne blitzen kurz auf
        if(random8()<chance){ uint16_t k=random8(n); arr[k] += CHSV((fxHue+hOff)%255, 220, 230); }
        break;
      case 1: // Drift: ein wandernder Stern pro Buchstabe
      {
        uint16_t pos = ((uint16_t)(gTime/(speedDiv?speedDiv:1)) + seed) % n;
        arr[pos] = CHSV((fxHue+hOff)%255, 255, 255);
        break;
      }
      case 2: // Trail-Drift: Stern mit kurzer Spur
      {
        uint16_t pos = ((uint16_t)(gTime/(speedDiv?speedDiv:1)) + seed) % n;
        arr[pos] = CHSV((fxHue+hOff)%255, 255, 255);
        if(pos>0) arr[pos-1] += CHSV((fxHue+hOff)%255, 200, 150);
        break;
      }
      case 3: // Breath-Twinkle: Grundhelligkeit pulsiert, seltene Sterne
      {
        uint8_t b = qadd8(40, (sin8(gTime*3 + seed*11)>>2));
        for(uint16_t i=0;i<n;i++) arr[i] += CHSV((fxHue+hOff+i)%255, 30, b);
        if(random8()<chance){ uint16_t k=random8(n); arr[k] += CHSV((fxHue+hOff)%255, 240, qadd8(120,b)); }
        break;
      }
    }
  };
  apply(ledsO,NUM_O,0);
  apply(ledsL,NUM_L,32);
  apply(ledsI,NUM_I,64);
  apply(ledsV,NUM_V,96);
  apply(ledsE,NUM_E,128);
  apply(ledsR,NUM_R,160);
}

// Neue Muster: Ripple (Wellen von der Mitte), Falling Stars, Scanner (KITT), Bar Breath
void renderRipple(uint8_t speedDiv, uint8_t fadeBy){
  gTime+=1;
  auto ripple=[&](CRGB* arr,uint16_t n,uint8_t hOff){
    if(n==0) return; uint16_t c = n/2; uint16_t r = (gTime/speedDiv)%(n+8); // Radius
    for(uint16_t i=0;i<n;i++){
      arr[i].fadeToBlackBy(fadeBy);
      uint16_t d = (i>c)? (i-c):(c-i);
      if(d== (r% (n/2+4))) arr[i] += CHSV((fxHue+hOff)%255,255,220);
    }
  };
  ripple(ledsO,NUM_O,0); ripple(ledsL,NUM_L,32); ripple(ledsI,NUM_I,64);
  ripple(ledsV,NUM_V,96); ripple(ledsE,NUM_E,128); ripple(ledsR,NUM_R,160);
}

void renderFallingStars(uint8_t fadeBy, uint8_t speedDiv, uint8_t count){
  gTime+=1;
  auto fall=[&](CRGB* arr,uint16_t n,uint8_t hOff){
    if(n==0) return; for(uint16_t i=0;i<n;i++) arr[i].fadeToBlackBy(fadeBy);
    for(uint8_t s=0;s<count;s++){
      uint16_t seed = (hOff>>5)*37 + s*53;
      uint16_t pos = (uint16_t)(n-1) - (((uint16_t)(gTime/speedDiv)+seed)%n);
      arr[pos] += CHSV((fxHue+hOff+s*5)%255,255,230);
      if(pos+1<n) arr[pos+1] += CHSV((fxHue+hOff+s*5)%255,200,140);
    }
  };
  fall(ledsO,NUM_O,0); fall(ledsL,NUM_L,32); fall(ledsI,NUM_I,64);
  fall(ledsV,NUM_V,96); fall(ledsE,NUM_E,128); fall(ledsR,NUM_R,160);
}

void renderScannerDual(uint8_t speedMul, uint8_t fadeBy){
  gTime+=1;
  auto scan=[&](CRGB* arr,uint16_t n,uint8_t hOff,uint8_t phase){
    if(n==0) return; for(uint16_t i=0;i<n;i++) arr[i].fadeToBlackBy(fadeBy);
    uint8_t s = sin8(gTime*speedMul+phase);
    uint16_t pos = (uint32_t)s*(n-1)/255;
    uint16_t pos2 = (n-1>pos)? (n-1-pos):0;
    arr[pos] = CHSV((fxHue+hOff)%255,255,255);
    arr[pos2] += CHSV((fxHue+hOff+16)%255,255,200);
  };
  scan(ledsO,NUM_O,0,0); scan(ledsL,NUM_L,32,32); scan(ledsI,NUM_I,64,64);
  scan(ledsV,NUM_V,96,96); scan(ledsE,NUM_E,128,128); scan(ledsR,NUM_R,160,160);
}

void renderBarBreath(uint8_t speedMul){
  gTime+=1;
  auto bar=[&](CRGB* arr,uint16_t n,uint8_t hOff,bool reverse){
    if(n==0) return; uint8_t s = sin8(gTime*speedMul);
    uint16_t k = (uint32_t)s*n/255; for(uint16_t i=0;i<n;i++){
      bool on = reverse ? (i>=n-k) : (i<k);
      uint8_t b = on ? qadd8(50,(sin8(gTime+i*7)>>2)) : 20;
      arr[i]= CHSV((fxHue+hOff+i*3)%255, 200, b);
    }
  };
  bar(ledsO,NUM_O,0,false); bar(ledsL,NUM_L,32,true); bar(ledsI,NUM_I,64,false);
  bar(ledsV,NUM_V,96,true); bar(ledsE,NUM_E,128,false); bar(ledsR,NUM_R,160,true);
}

// Neue Fade-basierte Muster ohne lineare/kreisende Bewegung
void renderLettersCrossfade(uint8_t cycleDiv){
  gTime+=1;
  uint8_t speed = 3;
  auto letterEnv=[&](uint8_t phase){ return qadd8(32,(sin8(gTime*speed + phase)>>1)); };
  uint8_t bO=letterEnv(0), bL=letterEnv(42), bI=letterEnv(84), bV=letterEnv(126), bE=letterEnv(168), bR=letterEnv(210);
  for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=CHSV((fxHue+0+i*2)%255,220,bO);
  for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=CHSV((fxHue+32+i*2)%255,220,bL);
  for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=CHSV((fxHue+64+i*2)%255,220,bI);
  for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=CHSV((fxHue+96+i*2)%255,220,bV);
  for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=CHSV((fxHue+128+i*2)%255,220,bE);
  for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=CHSV((fxHue+160+i*2)%255,220,bR);
}

void renderPerLedLFO(uint8_t speedMul,uint8_t hueStep,uint8_t baseB){
  gTime+=1;
  auto lfo=[&](uint16_t i,uint8_t seed){ return qadd8(baseB,(sin8(gTime*speedMul + seed)>>1)); };
  for(uint16_t i=0;i<NUM_O;i++){ uint8_t seed=(uint8_t)(i*37+11); ledsO[i]=CHSV((fxHue+i*hueStep)%255,220,lfo(i,seed)); }
  for(uint16_t i=0;i<NUM_L;i++){ uint8_t seed=(uint8_t)(i*37+23); ledsL[i]=CHSV((fxHue+32+i*hueStep)%255,220,lfo(i,seed)); }
  for(uint16_t i=0;i<NUM_I;i++){ uint8_t seed=(uint8_t)(i*37+35); ledsI[i]=CHSV((fxHue+64+i*hueStep)%255,220,lfo(i,seed)); }
  for(uint16_t i=0;i<NUM_V;i++){ uint8_t seed=(uint8_t)(i*37+47); ledsV[i]=CHSV((fxHue+96+i*hueStep)%255,220,lfo(i,seed)); }
  for(uint16_t i=0;i<NUM_E;i++){ uint8_t seed=(uint8_t)(i*37+59); ledsE[i]=CHSV((fxHue+128+i*hueStep)%255,220,lfo(i,seed)); }
  for(uint16_t i=0;i<NUM_R;i++){ uint8_t seed=(uint8_t)(i*37+71); ledsR[i]=CHSV((fxHue+160+i*hueStep)%255,220,lfo(i,seed)); }
}

void renderSegmentFadeAlt(uint8_t speedMul){
  gTime+=1;
  auto apply=[&](CRGB* arr,uint16_t n,uint8_t hOff,uint8_t phase){
    if(n==0) return; uint8_t s = sin8(gTime*speedMul + phase);
    uint8_t bA = qadd8(28, s>>1);
    uint8_t bB = qadd8(28, (255-s)>>1);
    uint16_t mid = n/2;
    for(uint16_t i=0;i<n;i++){
      uint8_t b = (i<mid)? bA : bB;
      arr[i] = CHSV((fxHue+hOff)%255, 220, b);
    }
  };
  apply(ledsO,NUM_O,0,0); apply(ledsL,NUM_L,32,42); apply(ledsI,NUM_I,64,84);
  apply(ledsV,NUM_V,96,126); apply(ledsE,NUM_E,128,168); apply(ledsR,NUM_R,160,210);
}

void renderLetterBloom(uint8_t cycleDiv){
  gTime+=1;
  uint8_t phase=(gTime/cycleDiv)%6;
  auto env=[&](uint8_t off){ return qadd8(40,(sin8(gTime*4 + off)>>1)); };
  uint8_t low=24;
  for(uint16_t i=0;i<NUM_O;i++) ledsO[i]=CHSV((fxHue+0+i*2)%255,220,(phase==0)? env(0):low);
  for(uint16_t i=0;i<NUM_L;i++) ledsL[i]=CHSV((fxHue+32+i*2)%255,220,(phase==1)? env(42):low);
  for(uint16_t i=0;i<NUM_I;i++) ledsI[i]=CHSV((fxHue+64+i*2)%255,220,(phase==2)? env(84):low);
  for(uint16_t i=0;i<NUM_V;i++) ledsV[i]=CHSV((fxHue+96+i*2)%255,220,(phase==3)? env(126):low);
  for(uint16_t i=0;i<NUM_E;i++) ledsE[i]=CHSV((fxHue+128+i*2)%255,220,(phase==4)? env(168):low);
  for(uint16_t i=0;i<NUM_R;i++) ledsR[i]=CHSV((fxHue+160+i*2)%255,220,(phase==5)? env(210):low);
}

void renderEasedSparkles(uint8_t fadeBy,uint8_t density){
  gTime+=1;
  auto tri=[&](uint8_t x){ return x<128? (x<<1) : ((255-x)<<1); };
  auto apply=[&](CRGB* arr,uint16_t n,uint8_t hOff,uint8_t seedOff){
    for(uint16_t i=0;i<n;i++) arr[i].fadeToBlackBy(fadeBy);
    uint8_t seed = seedOff;
    for(uint8_t k=0;k<density;k++){
      uint8_t idx = (seed + gTime*3 + k*17) % (n>0?n:1);
      uint8_t ph = (gTime*5 + k*53 + seed);
      uint8_t b = qadd8(32, tri(ph)>>1);
      arr[idx] += CHSV((fxHue+hOff+k*7)%255, 240, b);
    }
  };
  apply(ledsO,NUM_O,0,11); apply(ledsL,NUM_L,32,23); apply(ledsI,NUM_I,64,35);
  apply(ledsV,NUM_V,96,47); apply(ledsE,NUM_E,128,59); apply(ledsR,NUM_R,160,71);
}

void renderEffect(uint8_t id){
  fxHue+=1;
  switch(id){
    case 1:  renderTVGlow(); break;                                       // TV-Glow (sanftes Flackern)
    case 2:  renderPaletteScroll(paletteOcean,9); break;                   // Ocean Scroll
    case 3:  renderPaletteMorph(paletteOcean, paletteSunset, 7); break;    // Sunset Aurora Morph
    case 4:  renderNoiseHue(3,2,56); break;                                // Plasma Noise
    case 5:  renderNoiseSpark(24,160); break;                              // Lightning Noise Spark
    case 6:  renderRipple(5,20); break;                                    // Center Ripple
    case 7:  renderBouncingBalls(); break;                                 // Bouncing Balls (hüpfende Lichtpunkte)
    case 8:  renderScannerDual(3,22); break;                               // Dual Scanner
    case 9:  renderFireworks1D(); break;                                   // Fireworks 1D (Funken-Explosionen)
    case 10: renderSparkleCluster(22,18); break;                           // Sparkle Cluster
    case 11: renderEasedSparkles(18,3); break;                             // Eased Sparkles
    case 12: renderSegmentFadeAlt(3); break;                               // Segment Breather
    case 13: renderBarBreath(3); break;                                    // Bar Breath
    case 14: renderLettersCrossfade(24); break;                            // Letters Crossfade
    case 15: renderLetterBloom(28); break;                                 // Letter Bloom
    case 16: renderPhaseLetters(25); break;                                // Phase Letters
    case 17: renderPingPongPerLetter(22,3); break;                         // Ping-Pong Letters
    case 18: renderMirrorCenter(60); break;                                // Mirror Center
    case 19: renderRGBWave(9,1); break;                                    // RGB Wave
    case 20: renderPaletteScroll(paletteSunset,7); break;                  // Lava Flow (Palette)
    case 21: renderPaletteMorph(paletteSunset, paletteOcean, 11); break;   // Morphing Lava-Ocean
    case 22: renderOpposedFlow(7,13,48); break;                            // Gegenläufige Wellen
    case 23: renderRipple(5,20); break;                                    // Ripple (Wellen von der Mitte)
    case 24: renderNoiseHue(5,3,44); break;                                // Soft Plasma Noise
    case 25: renderFallingStars(22,2,2); break;                            // Falling Stars (herabfallende Sterne)
    case 26: renderRGBComet(18,3); break;                                  // RGB Comet
    case 27: renderFallingStars(22,2,2); break;                            // Falling Stars
    case 28: renderStars(3,18,8,2); break;                                 // Breath-Twinkle
    case 29: renderZigzagChase(3,18); break;                               // Zigzag Chase
    case 30: renderPerLedLFO(2,5,40); break;                               // Per-LED LFO
  }
}

// Dünne Wrapper für den Dispatcher
void newEffect01(){ renderEffect(1);} void newEffect02(){ renderEffect(2);} void newEffect03(){ renderEffect(3);} void newEffect04(){ renderEffect(4);} void newEffect05(){ renderEffect(5);} void newEffect06(){ renderEffect(6);} void newEffect07(){ renderEffect(7);} void newEffect08(){ renderEffect(8);} void newEffect09(){ renderEffect(9);} void newEffect10(){ renderEffect(10);} void newEffect11(){ renderEffect(11);} void newEffect12(){ renderEffect(12);} void newEffect13(){ renderEffect(13);} void newEffect14(){ renderEffect(14);} void newEffect15(){ renderEffect(15);} void newEffect16(){ renderEffect(16);} void newEffect17(){ renderEffect(17);} void newEffect18(){ renderEffect(18);} void newEffect19(){ renderEffect(19);} void newEffect20(){ renderEffect(20);} void newEffect21(){ renderEffect(21);} void newEffect22(){ renderEffect(22);} void newEffect23(){ renderEffect(23);} void newEffect24(){ renderEffect(24);} void newEffect25(){ renderEffect(25);}
// Alte Legacy-Effekte deaktiviert, um Flashgröße zu reduzieren
#if 0
// 21: Langsames Band (RibbonFlow) mit Helligkeitswellen über alle Buchstaben
void effectRibbonFlow() {
  baseHue += 1;
  uint8_t t = baseHue;
  for (uint16_t i=0;i<NUM_O;i++) ledsO[mapIndex(i,NUM_O,REV_O)] = CHSV(t + i*3, 255, qadd8(64, (sin8(t + i*6)>>1)));
  for (uint16_t i=0;i<NUM_L;i++) ledsL[mapIndex(i,NUM_L,REV_L)] = CHSV(t + 32 + i*3, 255, qadd8(64, (sin8(t + i*6)>>1)));
  for (uint16_t i=0;i<NUM_I;i++) ledsI[mapIndex(i,NUM_I,REV_I)] = CHSV(t + 64 + i*3, 255, qadd8(64, (sin8(t + i*6)>>1)));
  for (uint16_t i=0;i<NUM_V;i++) ledsV[mapIndex(i,NUM_V,REV_V)] = CHSV(t + 96 + i*3, 255, qadd8(64, (sin8(t + i*6)>>1)));
  for (uint16_t i=0;i<NUM_E;i++) ledsE[mapIndex(i,NUM_E,REV_E)] = CHSV(t + 128 + i*3,255, qadd8(64, (sin8(t + i*6)>>1)));
  for (uint16_t i=0;i<NUM_R;i++) ledsR[mapIndex(i,NUM_R,REV_R)] = CHSV(t + 160 + i*3,255, qadd8(64, (sin8(t + i*6)>>1)));
}

// 22: Sanfte Puls-Ketten durch jeden Buchstaben
void effectSoftPulseTrain() {
  static uint16_t t=0; t+=2;
  for (uint16_t i=0;i<NUM_O;i++) ledsO[mapIndex(i,NUM_O,REV_O)] = CHSV((t/4)%255,255, qadd8(48,(sin8(t + i*20)>>1)));
  for (uint16_t i=0;i<NUM_L;i++) ledsL[mapIndex(i,NUM_L,REV_L)] = CHSV(((t/4)+32)%255,255, qadd8(48,(sin8(t + i*20)>>1)));
  for (uint16_t i=0;i<NUM_I;i++) ledsI[mapIndex(i,NUM_I,REV_I)] = CHSV(((t/4)+64)%255,255, qadd8(48,(sin8(t + i*20)>>1)));
  for (uint16_t i=0;i<NUM_V;i++) ledsV[mapIndex(i,NUM_V,REV_V)] = CHSV(((t/4)+96)%255,255, qadd8(48,(sin8(t + i*20)>>1)));
  for (uint16_t i=0;i<NUM_E;i++) ledsE[mapIndex(i,NUM_E,REV_E)] = CHSV(((t/4)+128)%255,255, qadd8(48,(sin8(t + i*20)>>1)));
  for (uint16_t i=0;i<NUM_R;i++) ledsR[mapIndex(i,NUM_R,REV_R)] = CHSV(((t/4)+160)%255,255, qadd8(48,(sin8(t + i*20)>>1)));
}

// 25: Sehr langsamer Regenbogenfluss mit geringer Delta
void effectSlowRainbow() {
  baseHue += 1;
  fillRainbowLogical(ledsO, NUM_O, REV_O, baseHue, 1);
  fillRainbowLogical(ledsL, NUM_L, REV_L, baseHue+16, 1);
  fillRainbowLogical(ledsI, NUM_I, REV_I, baseHue+32, 1);
  fillRainbowLogical(ledsV, NUM_V, REV_V, baseHue+48, 1);
  fillRainbowLogical(ledsE, NUM_E, REV_E, baseHue+64, 1);
  fillRainbowLogical(ledsR, NUM_R, REV_R, baseHue+80, 1);
}
#endif

