#include <LiquidCrystal.h>
#include <SoftwareSerial.h>

LiquidCrystal lcd(12, 11, 10, 9, 8, 7);   // RS, E, D4, D5, D6, D7
SoftwareSerial esp(2, 3);                 // RX=2 (from NodeMCU D4), TX=3 unused

const byte BTN_START = 4;
const byte BTN_RESET = 5;

// true  = reset sets timer to 00:00:00 and stops it
// false = reset sets timer to 00:00:00 and it keeps running
const bool RESET_STOPS_TIMER = true;

const char* mons[] = {"JAN","FEB","MAR","APR","MAY","JUN",
                      "JUL","AUG","SEP","OCT","NOV","DEC"};

int yr, mo, dy, hh, mm, ss;
long daysLeft = 0;
bool synced = false;

char rx[48];
byte rxi = 0;

bool running = false;
unsigned long tStartMs = 0, accum = 0;

bool lastStartState = HIGH, lastResetState = HIGH;
unsigned long tbStart = 0, tbReset = 0;

bool pressed(byte pin, bool &last, unsigned long &t) {
  bool r = digitalRead(pin);
  if (r != last && millis() - t > 40) {
    t = millis();
    last = r;
    if (r == LOW) return true;
  }
  return false;
}

void readESP() {
  while (esp.available()) {
    char c = esp.read();
    if (c == '\n') {
      rx[rxi] = 0; rxi = 0;
      int Y, M, D, h, m, s;
      long left;
      if (sscanf(rx, "T,%d,%d,%d,%d,%d,%d,%ld", &Y, &M, &D, &h, &m, &s, &left) == 7
          && M >= 1 && M <= 12) {
        yr = Y; mo = M; dy = D; hh = h; mm = m; ss = s; daysLeft = left;
        synced = true;
      }
    } else if (c != '\r' && rxi < sizeof(rx) - 1) {
      rx[rxi++] = c;
    }
  }
}

void printLine(byte row, const char* s) {
  char buf[17];
  snprintf(buf, sizeof(buf), "%-16s", s);
  lcd.setCursor(0, row);
  lcd.print(buf);
}

void setup() {
  pinMode(BTN_START, INPUT_PULLUP);
  pinMode(BTN_RESET, INPUT_PULLUP);
  esp.begin(9600);
  lcd.begin(16, 2);
  printLine(0, "Waiting for WiFi");
  printLine(1, "TIMER: 00:00:00");
}

void loop() {
  readESP();

  if (pressed(BTN_START, lastStartState, tbStart)) {
    if (running) { accum += millis() - tStartMs; running = false; }
    else         { tStartMs = millis(); running = true; }
  }

  if (pressed(BTN_RESET, lastResetState, tbReset)) {
    accum = 0;
    if (RESET_STOPS_TIMER) running = false;
    else tStartMs = millis();
  }

  static unsigned long lastDraw = 0;
  if (millis() - lastDraw < 200) return;
  lastDraw = millis();

  char b[24];

  if (synced) {
    snprintf(b, sizeof(b), "%02d:%02d %02d%s%02d %ld",
             hh, mm, dy, mons[mo - 1], yr % 100, daysLeft);
    printLine(0, b);
  }

  unsigned long el = accum + (running ? millis() - tStartMs : 0);
  unsigned long secs = el / 1000;
  snprintf(b, sizeof(b), "TIMER: %02lu:%02lu:%02lu",
           (secs / 3600) % 100, (secs / 60) % 60, secs % 60);
  printLine(1, b);
}