#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <HTTPClient.h>
#include "time.h"

// ---------- OLED ----------
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ---------- PINS ----------
#define RELAY_LIGHT 5
#define RELAY_FAN   18
#define IR_PIN      32
#define TRIG1       27
#define ECHO1       26
#define LDR_PIN     34
#define DHTPIN      4
#define VOLTAGE_PIN 36

#define TOUCH_LIGHT T0  // GPIO 4
#define TOUCH_FAN   T3  // GPIO 15

#define DHTTYPE DHT22

#define PERSON_DISTANCE 200
#define TEMP_THRESHOLD 30.0
#define LIGHT_THRESHOLD 1200
#define OCCUPANCY_HOLD 5000

// ---------- WIFI & MQTT ----------
#define WIFI_SSID "YOUR_WIFI"
#define WIFI_PASS "YOUR_PASSWORD"
#define THINGSBOARD_SERVER "thingsboard.cloud"
#define THINGSBOARD_TOKEN  "YOUR_TOKEN"

// ---------- TELEGRAM ----------
#define BOT_TOKEN "YOUR_BOT_TOKEN"
#define GROUP_CHAT_ID "-5041372372"  // Replace with your group ID

WiFiClient espClient;
PubSubClient client(espClient);
DHT dht(DHTPIN, DHTTYPE);

// ---------- VARIABLES ----------
bool roomOccupied = false;
unsigned long lastDetected = 0;
bool afterHoursAlertSent = false;
bool fanStateManual = false;
bool lightStateManual = false;

// ---------- REAL-TIME ----------
const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 19800; // IST +5:30
const int daylightOffset_sec = 0;

// ---------- POWER SIMULATION ----------
float voltage = 230.0;     
float currentSim = 0.5;    
float totalPower = 0.0;
float energyConsumed = 0.0; // Wh

// ---------- FUNCTION PROTOTYPES ----------
float readUltrasonic(int trig, int echo);
void connectMQTT();
void sendAlertAfterHours();
void setupMQTTRPC();
void callback(char* topic, byte* payload, unsigned int length);

void setup() {
  Serial.begin(115200);

  pinMode(RELAY_LIGHT, OUTPUT);
  pinMode(RELAY_FAN, OUTPUT);
  digitalWrite(RELAY_LIGHT, HIGH);
  digitalWrite(RELAY_FAN, HIGH);

  pinMode(IR_PIN, INPUT);
  pinMode(TRIG1, OUTPUT);
  pinMode(ECHO1, INPUT);
  pinMode(LDR_PIN, INPUT);
  pinMode(VOLTAGE_PIN, INPUT);

  dht.begin();
  Wire.begin(21,22);

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found");
    while(true);
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);

  // ---------- WIFI ----------
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while(WiFi.status() != WL_CONNECTED){ delay(500); Serial.print("."); }
  Serial.println("WiFi connected");
  client.setServer(THINGSBOARD_SERVER, 1883);

  // ---------- NTP ----------
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);

  // ---------- RPC ----------
  setupMQTTRPC();
}

void loop() {
  if(!client.connected()) connectMQTT();
  client.loop();

  // ---------- TOUCH MANUAL CONTROL ----------
  static unsigned long lastTouchLight = 0;
  static unsigned long lastTouchFan = 0;
  if(touchRead(TOUCH_LIGHT) < 40 && millis() - lastTouchLight > 500){
    lightStateManual = !lightStateManual;
    lastTouchLight = millis();
  }
  if(touchRead(TOUCH_FAN) < 40 && millis() - lastTouchFan > 500){
    fanStateManual = !fanStateManual;
    lastTouchFan = millis();
  }

  // ---------- SENSOR READ ----------
  bool irDetected = (digitalRead(IR_PIN) == LOW);
  float dist = readUltrasonic(TRIG1, ECHO1);
  int ldrVal = analogRead(LDR_PIN);
  float temp = dht.readTemperature();

  // ---------- SIMULATED CURRENT ----------
  currentSim = (digitalRead(RELAY_FAN)==LOW ? 0.5 : 0) + (digitalRead(RELAY_LIGHT)==LOW ? 0.2 : 0);

  // ---------- GET REAL-TIME ----------
  struct tm timeinfo;
  if(!getLocalTime(&timeinfo)) Serial.println("Failed to obtain time");
  int hour = timeinfo.tm_hour;
  int min = timeinfo.tm_min;

  // ---------- OCCUPANCY LOGIC ----------
  bool occupancyDetected = false;
  bool afterHoursAlert = false;

  if(hour >= 8 && hour < 16){
    occupancyDetected = (dist>0 && dist<=PERSON_DISTANCE);
  } else {
    if(irDetected && (dist>0 && dist<=PERSON_DISTANCE)){
      occupancyDetected = true;
      afterHoursAlert = true;
    }
  }

  if(occupancyDetected){
    roomOccupied = true;
    lastDetected = millis();
  } else if(millis() - lastDetected >= OCCUPANCY_HOLD){
    roomOccupied = false;
  }

  // ---------- SEND ALERT AFTER HOURS ----------
  if(afterHoursAlert && !afterHoursAlertSent){
    sendAlertAfterHours();
    afterHoursAlertSent = true;
  } else if(!afterHoursAlert) afterHoursAlertSent = false;

  // ---------- LIGHT CONTROL ----------
  if(lightStateManual) digitalWrite(RELAY_LIGHT, LOW);
  else digitalWrite(RELAY_LIGHT, roomOccupied && ldrVal <= LIGHT_THRESHOLD ? LOW : HIGH);

  // ---------- FAN CONTROL ----------
  if(fanStateManual) digitalWrite(RELAY_FAN, LOW);
  else digitalWrite(RELAY_FAN, roomOccupied && temp >= TEMP_THRESHOLD ? LOW : HIGH);

  // ---------- POWER CALCULATION ----------
  totalPower = voltage * currentSim;
  energyConsumed += totalPower / 3600.0; // Wh per second

  // ---------- OLED ----------
  display.clearDisplay();
  display.setCursor(0,0);
  display.print("Time: "); display.print(hour); display.print(":"); display.println(min);
  display.print("Occ: "); display.println(roomOccupied?"YES":"NO");
  display.print("Light: "); display.println(digitalRead(RELAY_LIGHT)==LOW?"ON":"OFF");
  display.print("Fan: "); display.println(digitalRead(RELAY_FAN)==LOW?"ON":"OFF");
  display.print("Temp: "); display.print(temp); display.println("C");
  display.print("LDR: "); display.println(ldrVal);
  display.print("Power(W): "); display.println(totalPower);
  display.print("Energy(Wh): "); display.println(energyConsumed);
  display.display();

  // ---------- MQTT ----------
  String payload = String("{\"occupancy\":") + (roomOccupied?"true":"false") +
                   ",\"light\":" + (digitalRead(RELAY_LIGHT)==LOW?"true":"false") +
                   ",\"fan\":" + (digitalRead(RELAY_FAN)==LOW?"true":"false") +
                   ",\"power\":" + totalPower +
                   ",\"energy(Wh)\":" + energyConsumed + "}";
  client.publish("v1/devices/me/telemetry", payload.c_str());

  delay(1000);
}

// ---------- ULTRASONIC FUNCTION ----------
float readUltrasonic(int trig,int echo){
  digitalWrite(trig,LOW); delayMicroseconds(2);
  digitalWrite(trig,HIGH); delayMicroseconds(10);
  digitalWrite(trig,LOW);
  long dur = pulseIn(echo,HIGH,30000);
  if(dur==0) return -1;
  return (dur*0.0343)/2;
}

// ---------- MQTT CONNECT ----------
void connectMQTT(){
  while(!client.connected()){
    if(client.connect("ESP32Classroom",THINGSBOARD_TOKEN,"")){
      Serial.println("Connected to ThingsBoard");
    } else {
      Serial.print("Failed, rc="); Serial.print(client.state());
      delay(1000);
    }
  }
}

// ---------- SEND TELEGRAM ALERT (GROUP) ----------
void sendAlertAfterHours(){
  Serial.println("ALERT! Occupancy detected after class hours!");
  HTTPClient http;
  String text = "ALERT! Occupancy detected after class hours!";
  text.replace(" ", "%20"); // encode spaces

  String url = "https://api.telegram.org/bot" BOT_TOKEN "/sendMessage?chat_id=" GROUP_CHAT_ID "&text=" + text;
  http.begin(url);
  int httpCode = http.GET();
  if(httpCode > 0) {
    Serial.println("Telegram alert sent to group");
  } else {
    Serial.println("Failed to send alert (code " + String(httpCode) + ")");
  }
  http.end();
}

// ---------- RPC CALLBACK ----------
void callback(char* topic, byte* payload, unsigned int length){
  String message;
  for(int i=0; i<length; i++) message += (char)payload[i];

  // Fan control
  if(message.indexOf("setFan") >= 0){
    bool state = message.indexOf("true") >= 0;
    fanStateManual = state;
    digitalWrite(RELAY_FAN, state ? LOW : HIGH);
    String responseTopic = String(topic);
    responseTopic.replace("request", "response");
    client.publish(responseTopic.c_str(), state ? "true" : "false");
  }

  // Light control
  if(message.indexOf("setLight") >= 0){
    bool state = message.indexOf("true") >= 0;
    lightStateManual = state;
    digitalWrite(RELAY_LIGHT, state ? LOW : HIGH);
    String responseTopic = String(topic);
    responseTopic.replace("request", "response");
    client.publish(responseTopic.c_str(), state ? "true" : "false");
  }
}

// ---------- SETUP RPC ----------
void setupMQTTRPC(){
  client.setCallback(callback);
  client.subscribe("v1/devices/me/rpc/request/+");
}
