#include <WiFi.h>
#include <HTTPClient.h>

// WiFi credentials
const char* ssid = "BossingAlbertBugoy_2.4_G";
const char* password = "YOUR_WIFI_PASSWORD";

// ThingSpeak Write API Key
String writeAPIKey = "YOUR_THINGSPEAK_WRITE_API_KEY";

const char* server = "http://api.thingspeak.com/update";

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  randomSeed(analogRead(0));
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {

    // Near-optimal dummy values for tilapia culture
    float temp = random(270, 301) / 10.0;   // 27.0 to 30.0 °C
    float ph   = random(720, 781) / 100.0;  // 7.20 to 7.80 pH
    float DO   = random(550, 701) / 100.0;  // 5.50 to 7.00 mg/L

    String url = String(server) +
                 "?api_key=" + writeAPIKey +
                 "&field1=" + String(temp, 1) +
                 "&field2=" + String(ph, 2) +
                 "&field3=" + String(DO, 2);

    HTTPClient http;
    http.begin(url);

    int httpCode = http.GET();
    String payload = http.getString();

    Serial.println("Data sent to ThingSpeak:");
    Serial.print("Temperature: ");
    Serial.print(temp);
    Serial.println(" °C");

    Serial.print("pH: ");
    Serial.println(ph);

    Serial.print("DO: ");
    Serial.print(DO);
    Serial.println(" mg/L");

    Serial.print("HTTP Code: ");
    Serial.println(httpCode);

    Serial.print("ThingSpeak Response: ");
    Serial.println(payload);
    Serial.println("-------------------------");

    http.end();

  } else {
    Serial.println("WiFi disconnected. Reconnecting...");
    WiFi.begin(ssid, password);
  }

  // ThingSpeak should not be updated too fast; 20 seconds is safe.
  delay(20000);
}