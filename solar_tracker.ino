#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C *lcd = NULL;
unsigned long lastLcd = 0;
bool night = false;

Servo horizontal;        // Horizontal Servo Motor
int servohori = 180;
int servohoriLimitHigh = 175;
int servohoriLimitLow  = 5;

Servo vertical;          // Vertical Servo Motor
int servovert = 45;
int servovertLimitHigh = 160;
int servovertLimitLow  = 1;

// LDR pin connections
int ldrlt = A0;  // Bottom Left  LDR
int ldrrt = A3;  // Bottom Right LDR
int ldrld = A1;  // Top Left     LDR
int ldrrd = A2;  // Top Right    LDR

const int darkThreshold = 80;   // خليه 0 لو عايز تلغي وضع الليل وقت الاختبار
const int parkHori = 180;       // نفس وضع البداية
const int parkVert = 45;

byte findLcdAddress() {
  const byte addrs[2] = {0x27, 0x3F};
  for (byte i = 0; i < 2; i++) {
    Wire.beginTransmission(addrs[i]);
    if (Wire.endTransmission() == 0) return addrs[i];
  }
  return 0x27;
}

void showLcd(bool isNight, int light) {
  if (lcd == NULL) return;
  char buf[17];
  lcd->setCursor(0, 0);
  lcd->print(isNight ? "NIGHT MODE      " : "TRACKING MODE   ");
  snprintf(buf, sizeof(buf), "H%3d V%3d L%4d ", servohori, servovert, light);
  lcd->setCursor(0, 1);
  lcd->print(buf);
}

void setup() {
  Serial.begin(9600);

  horizontal.attach(2);
  vertical.attach(13);
  horizontal.write(180);
  vertical.write(45);
  delay(2500);

  Wire.begin();
#ifdef WIRE_HAS_TIMEOUT
  Wire.setWireTimeout(3000, true);
#endif
  lcd = new LiquidCrystal_I2C(findLcdAddress(), 16, 2);
  lcd->init();
  lcd->backlight();
  lcd->clear();
  lcd->print("Solar Tracker");
}

void loop() {
  int lt = analogRead(ldrlt);
  int rt = analogRead(ldrrt);
  int ld = analogRead(ldrld);
  int rd = analogRead(ldrrd);

  int dtime = 10;
  int tol   = 90;  // Tolerance — adjust for sensitivity

  // ----- الشاشة + وضع الليل (إضافة فوق الكود الأصلي) -----
  int maxLight = max(max(lt, rt), max(ld, rd));
  if (maxLight < darkThreshold) night = true;
  else if (maxLight > darkThreshold + 40) night = false;

  if (millis() - lastLcd >= 500) {
    lastLcd = millis();
    showLcd(night, maxLight);
    Serial.print("lt=");  Serial.print(lt);
    Serial.print(" rt="); Serial.print(rt);
    Serial.print(" ld="); Serial.print(ld);
    Serial.print(" rd="); Serial.print(rd);
    Serial.print(" H=");  Serial.print(servohori);
    Serial.print(" V=");  Serial.print(servovert);
    Serial.println(night ? " NIGHT" : " TRACK");
  }

  if (night) {
    if (servohori < parkHori) servohori++;
    else if (servohori > parkHori) servohori--;
    if (servovert < parkVert) servovert++;
    else if (servovert > parkVert) servovert--;
    horizontal.write(servohori);
    vertical.write(servovert);
    delay(dtime);
    return;
  }
  // ----------------------------------------------------------

  int avt = (lt + rt) / 2;  // Average top
  int avd = (ld + rd) / 2;  // Average bottom
  int avl = (lt + ld) / 2;  // Average left
  int avr = (rt + rd) / 2;  // Average right

  int dvert  = avt - avd;
  int dhoriz = avl - avr;

  if (abs(dvert) > tol) {
    if (avt > avd) {
      servovert = --servovert;
      if (servovert < servovertLimitLow) servovert = servovertLimitLow;
    } else {
      servovert = ++servovert;
      if (servovert > servovertLimitHigh) servovert = servovertLimitHigh;
    }
    vertical.write(servovert);
  }

  if (abs(dhoriz) > tol) {
    if (avl > avr) {
      servohori = --servohori;
      if (servohori < servohoriLimitLow) servohori = servohoriLimitLow;
    } else {
      servohori = ++servohori;
      if (servohori > servohoriLimitHigh) servohori = servohoriLimitHigh;
    }
    horizontal.write(servohori);
  }

  delay(dtime);
}
