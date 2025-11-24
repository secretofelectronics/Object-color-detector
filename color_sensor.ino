// ----------- Libraries -----------
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED setup
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// TCS3200 Pins
const int S0 = 4;
const int S1 = 5;
const int S2 = 6;
const int S3 = 7;
const int OUT = 8;

unsigned long redFreq, greenFreq, blueFreq;

void setup() {

  // Start OLED
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0, 0);
  display.println("Color Sensor");
  display.display();
  delay(1000);

  // TCS3200 Pin modes
  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  pinMode(OUT, INPUT);

  // Frequency scaling 20%
  digitalWrite(S0, HIGH);
  digitalWrite(S1, LOW);
}

unsigned long readColor(String color) {
  if (color == "RED")   { digitalWrite(S2, LOW);  digitalWrite(S3, LOW); }
  if (color == "BLUE")  { digitalWrite(S2, LOW);  digitalWrite(S3, HIGH); }
  if (color == "GREEN") { digitalWrite(S2, HIGH); digitalWrite(S3, HIGH); }

  delay(50);
  return pulseIn(OUT, LOW);
}

String getColorName(int R, int G, int B) {

  // ---- Basic Colors ----
  if (R < 30 && G < 30 && B < 30) return "BLACK";
  if (R > 210 && G > 210 && B > 210) return "WHITE";

  // Gray detection
  if (abs(R - G) < 20 && abs(G - B) < 20 && abs(R - B) < 20 && R > 60 && R < 200)
    return "GRAY";

  // ---- Reds ----
  if (R > 180 && G < 80 && B < 80) return "RED";
  if (R > 150 && G < 60 && B < 60) return "DARK RED";

  // ---- Orange ----
  if (R > 200 && G > 100 && G < 180 && B < 80) return "ORANGE";

  // ---- Yellow ----
  if (R > 180 && G > 180 && B < 100) return "YELLOW";

  // ---- Greens ----
  if (G > 150 && R < 120 && B < 120) return "GREEN";
  if (G > 180 && B < 80 && R < 80) return "BRIGHT GREEN";
  if (G > 120 && B > 120 && R < 100) return "CYAN";

  // ---- Blues ----
  if (B > 160 && R < 100 && G < 100) return "BLUE";
  if (B > 200 && R < 120 && G < 120) return "DEEP BLUE";
  if (B > 150 && R > 100 && G < 120) return "PURPLE";
  if (B > 150 && R > 130 && G < 100) return "MAGENTA";

  // ---- Pink ----
  if (R > 200 && G < 150 && B > 150) return "PINK";

  // ---- Brown ----
  if (R > 120 && G > 60 && G < 120 && B < 80) return "BROWN";

  // ---- Light Colors ----
  if (R > 170 && G > 170 && B > 170) return "LIGHT GRAY";
  if (B > 150 && G > 150 && R < 120) return "LIGHT BLUE";
  if (G > 160 && R > 160 && B < 120) return "LIGHT YELLOW";

  return "UNKNOWN";
}


void loop() {

  redFreq   = readColor("RED");
  greenFreq = readColor("GREEN");
  blueFreq  = readColor("BLUE");

  int R = map(redFreq,   30, 300, 255, 0);
  int G = map(greenFreq, 30, 300, 255, 0);
  int B = map(blueFreq,  30, 300, 255, 0);

  R = constrain(R, 0, 255);
  G = constrain(G, 0, 255);
  B = constrain(B, 0, 255);

  String colorName = getColorName(R, G, B);

  // -------- Display on OLED --------
  display.clearDisplay();
  display.setCursor(0, 10);
  display.setTextSize(2);
  display.println("Color:");
  display.setCursor(0, 35);
  display.setTextSize(1);
  display.println(colorName);
  display.display();

  delay(300);
}
