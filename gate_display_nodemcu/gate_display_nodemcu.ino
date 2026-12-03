#include <ESP8266WiFi.h>
#include <time.h>

const char* ssid = "YOUR_WIFI_NAME";
const char* pass = "YOUR_PASSWORD";

// GATE 2027 first exam day
const int EX_Y = 2027, EX_M = 2, EX_D = 6;

long daysFromCivil(int y, int m, int d) {
  y -= (m <= 2);
  long era = (y >= 0 ? y : y - 399) / 400;
  unsigned yoe = y - era * 400;
  unsigned doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
  unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
  return era * 146097L + doe - 719468L;
}

void setup() {
  Serial.begin(115200);    // USB, for the Serial Monitor
  Serial1.begin(9600);     // UART1, TX only on D4 (GPIO2) -> Uno D2

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println("\nWiFi connected");

  configTime(19800, 0, "pool.ntp.org", "time.google.com");  // IST = UTC+5:30
}

void loop() {
  static unsigned long last = 0;
  if (millis() - last >= 1000) {
    last = millis();
    time_t now = time(nullptr);
    if ((unsigned long)now > 1700000000UL) {     // time has synced
      struct tm *t = localtime(&now);
      int Y = t->tm_year + 1900, M = t->tm_mon + 1, D = t->tm_mday;
      long left = daysFromCivil(EX_Y, EX_M, EX_D) - daysFromCivil(Y, M, D);
      if (left < 0) left = 0;

      char buf[48];
      snprintf(buf, sizeof(buf), "T,%04d,%02d,%02d,%02d,%02d,%02d,%ld\n",
               Y, M, D, t->tm_hour, t->tm_min, t->tm_sec, left);
      Serial1.print(buf);   // to the Uno over UART
      Serial.print(buf);    // also to the PC for checking
    }
  }
}