#define BLYNK_PRINT Serial
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

// Relay control pins
#define RELAY1 D1
#define RELAY2 D2
#define RELAY3 D5
#define RELAY4 D6

// Sensor pins (optional)
#define DHTPIN D3
#define PIR_PIN D7

char auth[] = "Your_Blynk_Auth_Token"; // Get from Blynk app
char ssid[] = "Your_WiFi_SSID";
char pass[] = "Your_WiFi_Password";

// Variables for automation
bool autoMode = false;
int scheduleStart = 0;
int scheduleEnd = 0;

void setup() {
  Serial.begin(9600);
  
  // Initialize relay pins
  pinMode(RELAY1, OUTPUT);
  pinMode(RELAY2, OUTPUT);
  pinMode(RELAY3, OUTPUT);
  pinMode(RELAY4, OUTPUT);
  
  // Initialize sensors (optional)
  pinMode(PIR_PIN, INPUT);
  
  // Start with all relays OFF
  digitalWrite(RELAY1, HIGH); // Active LOW relay module
  digitalWrite(RELAY2, HIGH);
  digitalWrite(RELAY3, HIGH);
  digitalWrite(RELAY4, HIGH);
  
  // Connect to WiFi and Blynk
  Blynk.begin(auth, ssid, pass);
}

void loop() {
  Blynk.run();
  
  // Motion-based automation (optional)
  if(autoMode && digitalRead(PIR_PIN)) {
    digitalWrite(RELAY1, LOW); // Turn on lights when motion detected
    Blynk.virtualWrite(V5, 1); // Update app status
  }
  
  // Time-based automation
  if(scheduleStart > 0 && scheduleEnd > 0) {
    int currentHour = hour(); // Requires NTP time sync
    if(currentHour >= scheduleStart && currentHour < scheduleEnd) {
      digitalWrite(RELAY4, LOW); // Turn on scheduled device
    } else {
      digitalWrite(RELAY4, HIGH);
    }
  }
}

// Blynk virtual pin handlers
BLYNK_WRITE(V1) { // Relay 1 control
  int value = param.asInt();
  digitalWrite(RELAY1, value ? LOW : HIGH);
}

BLYNK_WRITE(V2) { // Relay 2 control
  int value = param.asInt();
  digitalWrite(RELAY2, value ? LOW : HIGH);
}

BLYNK_WRITE(V3) { // Relay 3 control
  int value = param.asInt();
  digitalWrite(RELAY3, value ? LOW : HIGH);
}

BLYNK_WRITE(V4) { // Relay 4 control
  int value = param.asInt();
  digitalWrite(RELAY4, value ? LOW : HIGH);
}

BLYNK_WRITE(V5) { // Auto mode toggle
  autoMode = param.asInt();
}

BLYNK_WRITE(V6) { // Schedule start time
  scheduleStart = param.asInt();
}

BLYNK_WRITE(V7) { // Schedule end time
  scheduleEnd = param.asInt();
}

// Notification if device goes offline
BLYNK_CONNECTED() {
  Blynk.syncAll();
  Blynk.notify("Home automation system connected!");
}

// Optional - Sensor data reporting
void sendSensorData() {
  // Example with DHT11
  float temp = dht.readTemperature();
  float humidity = dht.readHumidity();
  
  Blynk.virtualWrite(V8, temp);
  Blynk.virtualWrite(V9, humidity);
  
  if(temp > 30) {
    Blynk.notify("Warning: High temperature detected!");
  }
}