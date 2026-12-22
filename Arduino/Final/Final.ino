// ================================================================
//         RC ROBOT - FINAL REVISED (5 SENSORS)
// ================================================================
#include <SoftwareSerial.h>
#include <DHT.h>

// --- HC-05 Bluetooth ---
#define BT_RX_PIN   10   
#define BT_TX_PIN   11   

// --- 4-Relay Motor Control (Active Low) ---
#define RELAY_LEFT_FWD   2   
#define RELAY_LEFT_BWD   3   
#define RELAY_RIGHT_FWD  4   
#define RELAY_RIGHT_BWD  5   

// --- 1. HW531 (TCS3200) Color Sensor ---
#define S0 12
#define S1 13
#define S2 A2
#define S3 A3
#define sensorOut A5

// --- 2. DHT11 Temperature & Humidity ---
#define DHT_PIN       6
#define DHT_TYPE      DHT11

// --- 3. MQ-2 Smoke / Gas (Analog + Digital) ---
#define MQ2_AO        A0
#define MQ2_DO        8

// --- 4. HW103 Soil Moisture (Digital Only) ---
#define SOIL_DO       9

// --- 5. Vibration Sensor (Digital Only) ---
#define VIBRATION_DO  7

SoftwareSerial BT(BT_RX_PIN, BT_TX_PIN);
DHT dht(DHT_PIN, DHT_TYPE);

void setup() {
  Serial.begin(9600);
  BT.begin(9600);
  dht.begin();

  // Color Sensor Pins 
  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  pinMode(sensorOut, INPUT);
  
  // Set frequency scaling to 20%
  digitalWrite(S0, HIGH);
  digitalWrite(S1, LOW);

  // Relay Setup
  pinMode(RELAY_LEFT_FWD,  OUTPUT);
  pinMode(RELAY_LEFT_BWD,  OUTPUT);
  pinMode(RELAY_RIGHT_FWD, OUTPUT);
  pinMode(RELAY_RIGHT_BWD, OUTPUT);
  stopMotors(); 

  // Sensor Digital Pins
  pinMode(MQ2_DO,       INPUT);
  pinMode(SOIL_DO,      INPUT);
  pinMode(VIBRATION_DO, INPUT);

  sendMsg("=== RC Robot Online ===");
}

void loop() {
  if (BT.available()) {
    char cmd = (char)BT.read();
    switch (cmd) {
      // --- Movement ---
      case 'F': moveForward(); break;
      case 'B': moveBackward(); break;
      case 'L': turnLeft(); break;
      case 'R': turnRight(); break;
      case 'S': stopMotors(); break;

      // --- Sensors ---
      case '1': readColor();     break; // HW531 Color
      case '2': readTemp();      break; // DHT11 Temp
      case '3': readGas();       break; // MQ-2 Gas
      case '4': readMoisture();  break; // HW103 Moisture
      case '5': readVibration(); break; // Vibration
      case '0': readAll();       break; 

      default:  sendMsg("[ERR] Unknown: " + String(cmd)); break;
    }
  }
}

void sendMsg(String msg) {
  Serial.println(msg);
  BT.println(msg);
}

// --- Sensor Functions ---

void readColor() {
  int r, g, b;
  digitalWrite(S2, LOW); digitalWrite(S3, LOW); // Red
  r = pulseIn(sensorOut, LOW);
  delay(50);
  digitalWrite(S2, HIGH); digitalWrite(S3, HIGH); // Green
  g = pulseIn(sensorOut, LOW);
  delay(50);
  digitalWrite(S2, LOW); digitalWrite(S3, HIGH); // Blue
  b = pulseIn(sensorOut, LOW);
  
  String result = "Unknown";
  if (r < g && r < b) result = "RED";
  else if (g < r && g < b) result = "GREEN";
  else if (b < r && b < g) result = "BLUE";

  sendMsg("[COLOR] R:" + String(r) + " G:" + String(g) + " B:" + String(b));
  sendMsg("[RESULT] Color: " + result);
}

void readTemp() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  if (isnan(h) || isnan(t)) {
    sendMsg("[DHT11] Error!");
  } else {
    sendMsg("[DHT11] Temp: " + String(t, 1) + "C | Hum: " + String(h, 1) + "%");
  }
}

void readGas() {
  int aVal = analogRead(MQ2_AO);
  int dVal = digitalRead(MQ2_DO);
  sendMsg("[MQ2] Level: " + String(aVal) + (dVal == LOW ? " !!GAS!!" : " OK"));
}

void readMoisture() {
  int val = digitalRead(SOIL_DO);
  sendMsg("[HW103] Status: " + String(val == LOW ? "WET" : "DRY"));
}

void readVibration() {
  int val = digitalRead(VIBRATION_DO);
  sendMsg("[VIB] Status: " + String(val == HIGH ? "VIBRATING" : "STABLE"));
}

void readAll() {
  sendMsg("--- Full Scan ---");
  readColor(); readTemp(); readGas(); readMoisture(); readVibration();
}

// --- Motor Control (Active Low) ---
void stopMotors() {
  digitalWrite(RELAY_LEFT_FWD, HIGH); digitalWrite(RELAY_LEFT_BWD, HIGH);
  digitalWrite(RELAY_RIGHT_FWD, HIGH); digitalWrite(RELAY_RIGHT_BWD, HIGH);
}

void moveForward() {
  stopMotors();
  digitalWrite(RELAY_LEFT_FWD, LOW); digitalWrite(RELAY_RIGHT_FWD, LOW);
}

void moveBackward() {
  stopMotors();
  digitalWrite(RELAY_LEFT_BWD, LOW); digitalWrite(RELAY_RIGHT_BWD, LOW);
}

void turnLeft() {
  stopMotors();
  digitalWrite(RELAY_RIGHT_FWD, LOW);
}

void turnRight() {
  stopMotors();
  digitalWrite(RELAY_LEFT_FWD, LOW);
}