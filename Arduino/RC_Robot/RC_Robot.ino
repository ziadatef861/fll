// ================================================================
//         RC ROBOT - Arduino Uno + HC-05 + MIT App Inventor
// ================================================================
//  MOVEMENT  : 4-Relay module (2 motors, differential drive)
//  BLUETOOTH : HC-05 (SoftwareSerial pins 10 RX / 11 TX)
//  SENSORS   : DHT11, MQ-2, HW-103 (Soil), HW531 (Light/LDR),
//              HW036 (Flame), Vibration Sensor
// ================================================================
//
//  COMMAND MAP (send single char from MIT App Inventor):
//  -------------------------------------------------------
//  'F'  →  Move Forward
//  'B'  →  Move Backward
//  'L'  →  Turn Left
//  'R'  →  Turn Right
//  'S'  →  Stop
//  '1'  →  Read DHT11 (Temp & Humidity)
//  '2'  →  Read MQ-2  (Smoke / Gas)
//  '3'  →  Read HW-103 (Soil Moisture)
//  '4'  →  Read HW531  (Light Intensity)
//  '5'  →  Read HW036  (Flame)
//  '6'  →  Read Vibration Sensor
//  '0'  →  Read ALL Sensors at once
// ================================================================
//
//  PIN WIRING SUMMARY:
//  -------------------------------------------------------
//  HC-05 TX  → Arduino D10 (BT_RX)
//  HC-05 RX  → Arduino D11 (BT_TX) [use voltage divider!]
//  Relay IN1 → D2  (Left Motor  Forward)
//  Relay IN2 → D3  (Left Motor  Backward)
//  Relay IN3 → D4  (Right Motor Forward)
//  Relay IN4 → D5  (Right Motor Backward)
//  DHT11 DAT → D6
//  Vibration DO → D7  | AO → A4
//  MQ-2      DO → D8  | AO → A0
//  HW-103    DO → D9  | AO → A1
//  HW531     DO → D12 | AO → A2
//  HW036     DO → D13 | AO → A3
//
//  NOTE: Relay modules are typically ACTIVE LOW:
//        LOW  = Relay ON  (motor spinning)
//        HIGH = Relay OFF (motor stopped)
// ================================================================

#include <SoftwareSerial.h>
#include <DHT.h>

// ======================== PIN DEFINITIONS ========================

// --- HC-05 Bluetooth ---
#define BT_RX_PIN   10   // Connect to HC-05 TX
#define BT_TX_PIN   11   // Connect to HC-05 RX (use 1kΩ+2kΩ divider)

// --- 4-Relay Motor Control ---
#define RELAY_LEFT_FWD   2   // Left  Motor → Forward
#define RELAY_LEFT_BWD   3   // Left  Motor → Backward
#define RELAY_RIGHT_FWD  4   // Right Motor → Forward
#define RELAY_RIGHT_BWD  5   // Right Motor → Backward

// --- DHT11 Temperature & Humidity ---
#define DHT_PIN     6
#define DHT_TYPE    DHT11

// --- Vibration Sensor ---
#define VIBRATION_DO  7
#define VIBRATION_AO  A4

// --- MQ-2 Smoke / Gas Sensor ---
#define MQ2_DO   8
#define MQ2_AO   A0

// --- HW-103 Soil Moisture Sensor ---
#define SOIL_DO  9
#define SOIL_AO  A1

// --- HW531 Light Intensity (LDR) ---
#define LIGHT_DO  12
#define LIGHT_AO  A2

// --- HW036 Flame Sensor ---
#define FLAME_DO  13
#define FLAME_AO  A3

// ======================== OBJECTS ========================

SoftwareSerial BT(BT_RX_PIN, BT_TX_PIN);
DHT dht(DHT_PIN, DHT_TYPE);

// ======================== SETUP ========================

void setup() {
  // Hardware Serial → USB Serial Monitor (for debugging)
  Serial.begin(9600);

  // SoftwareSerial → HC-05 Bluetooth module
  BT.begin(9600);

  // DHT sensor
  dht.begin();

  // Relay pins — start HIGH (OFF) to avoid motors spinning on boot
  pinMode(RELAY_LEFT_FWD,  OUTPUT);
  pinMode(RELAY_LEFT_BWD,  OUTPUT);
  pinMode(RELAY_RIGHT_FWD, OUTPUT);
  pinMode(RELAY_RIGHT_BWD, OUTPUT);
  stopMotors();

  // Sensor digital pins
  pinMode(VIBRATION_DO, INPUT);
  pinMode(MQ2_DO,       INPUT);
  pinMode(SOIL_DO,      INPUT);
  pinMode(LIGHT_DO,     INPUT);
  pinMode(FLAME_DO,     INPUT);

  sendMsg("=== RC Robot Online ===");
  sendMsg("Waiting for commands...");
}

// ======================== MAIN LOOP ========================

void loop() {
  if (BT.available()) {
    char cmd = (char)BT.read();

    switch (cmd) {

      // -------- MOVEMENT COMMANDS --------
      case 'F':
        moveForward();
        sendMsg("[CMD] Moving Forward");
        break;

      case 'B':
        moveBackward();
        sendMsg("[CMD] Moving Backward");
        break;

      case 'L':
        turnLeft();
        sendMsg("[CMD] Turning Left");
        break;

      case 'R':
        turnRight();
        sendMsg("[CMD] Turning Right");
        break;

      case 'S':
        stopMotors();
        sendMsg("[CMD] Stopped");
        break;

      // -------- SENSOR COMMANDS --------
      case '1':
        readDHT11();
        break;

      case '2':
        readMQ2();
        break;

      case '3':
        readSoilMoisture();
        break;

      case '4':
        readLightSensor();
        break;

      case '5':
        readFlameSensor();
        break;

      case '6':
        readVibrationSensor();
        break;

      case '0':
        readAllSensors();
        break;

      default:
        sendMsg("[ERR] Unknown command: " + String(cmd));
        break;
    }
  }
}

// ======================== HELPER: SEND TO BOTH ========================
// Sends a message to both Serial Monitor (USB) AND Bluetooth (HC-05)
void sendMsg(String msg) {
  Serial.println(msg);
  BT.println(msg);
}

// ======================== MOTOR FUNCTIONS ========================

// Stop all motors first to prevent short-circuit across relays
void stopMotors() {
  digitalWrite(RELAY_LEFT_FWD,  HIGH);  // OFF
  digitalWrite(RELAY_LEFT_BWD,  HIGH);  // OFF
  digitalWrite(RELAY_RIGHT_FWD, HIGH);  // OFF
  digitalWrite(RELAY_RIGHT_BWD, HIGH);  // OFF
}

void moveForward() {
  stopMotors();                          // Reset all relays first
  digitalWrite(RELAY_LEFT_FWD,  LOW);   // Left  Motor ON  → Forward
  digitalWrite(RELAY_RIGHT_FWD, LOW);   // Right Motor ON  → Forward
}

void moveBackward() {
  stopMotors();
  digitalWrite(RELAY_LEFT_BWD,  LOW);   // Left  Motor ON  → Backward
  digitalWrite(RELAY_RIGHT_BWD, LOW);   // Right Motor ON  → Backward
}

void turnLeft() {
  stopMotors();
  // Only right motor forward → robot pivots left
  digitalWrite(RELAY_RIGHT_FWD, LOW);
}

void turnRight() {
  stopMotors();
  // Only left motor forward → robot pivots right
  digitalWrite(RELAY_LEFT_FWD, LOW);
}

// ======================== SENSOR FUNCTIONS ========================

// --- DHT11: Temperature & Humidity ---
void readDHT11() {
  sendMsg("--- DHT11 Reading ---");
  float temp = dht.readTemperature();   // Celsius
  float hum  = dht.readHumidity();

  if (isnan(temp) || isnan(hum)) {
    sendMsg("[DHT11] ERROR: Sensor not responding! Check wiring.");
    return;
  }

  sendMsg("  Temperature : " + String(temp, 1) + " °C");
  sendMsg("  Humidity    : " + String(hum,  1) + " %");
}

// --- MQ-2: Smoke / Flammable Gas ---
void readMQ2() {
  sendMsg("--- MQ-2 Gas/Smoke Reading ---");
  int  aoVal = analogRead(MQ2_AO);          // 0–1023 (raw concentration)
  int  doVal = digitalRead(MQ2_DO);         // LOW = threshold exceeded

  String status = (doVal == LOW) ? "!! GAS DETECTED !!" : "Clear";
  sendMsg("  Raw (AO) : " + String(aoVal) + " / 1023");
  sendMsg("  Status   : " + status);
}

// --- HW-103: Soil Moisture ---
void readSoilMoisture() {
  sendMsg("--- HW-103 Soil Moisture Reading ---");
  int  aoVal = analogRead(SOIL_AO);         // Higher value = drier soil
  int  doVal = digitalRead(SOIL_DO);        // LOW = moisture above threshold

  // Invert AO for intuitive % (wet sensor → low AO → high moisture %)
  int moisturePct = map(aoVal, 1023, 0, 0, 100);
  moisturePct = constrain(moisturePct, 0, 100);

  String status = (doVal == LOW) ? "WET (above threshold)" : "DRY (below threshold)";
  sendMsg("  Raw (AO)     : " + String(aoVal));
  sendMsg("  Moisture ~   : " + String(moisturePct) + " %");
  sendMsg("  DO Status    : " + status);
}

// --- HW531: Light Intensity (LDR) ---
void readLightSensor() {
  sendMsg("--- HW531 Light Intensity Reading ---");
  int  aoVal = analogRead(LIGHT_AO);        // Higher value = more light
  int  doVal = digitalRead(LIGHT_DO);       // LOW = above light threshold

  int lightPct = map(aoVal, 0, 1023, 0, 100);
  String status = (doVal == LOW) ? "BRIGHT (above threshold)" : "DARK (below threshold)";
  sendMsg("  Raw (AO)   : " + String(aoVal));
  sendMsg("  Light ~    : " + String(lightPct) + " %");
  sendMsg("  DO Status  : " + status);
}

// --- HW036: Flame Sensor ---
void readFlameSensor() {
  sendMsg("--- HW036 Flame Sensor Reading ---");
  int  aoVal = analogRead(FLAME_AO);        // Lower value = flame closer/stronger
  int  doVal = digitalRead(FLAME_DO);       // LOW = flame detected

  String status = (doVal == LOW) ? "!! FLAME DETECTED !!" : "No Flame";
  sendMsg("  Raw (AO) : " + String(aoVal) + " / 1023");
  sendMsg("  Status   : " + status);
}

// --- Vibration Sensor ---
void readVibrationSensor() {
  sendMsg("--- Vibration Sensor Reading ---");
  int  aoVal = analogRead(VIBRATION_AO);    // Vibration intensity (raw)
  int  doVal = digitalRead(VIBRATION_DO);   // HIGH = vibration detected (most modules)

  String status = (doVal == HIGH) ? "VIBRATION DETECTED!" : "Stable / No Vibration";
  sendMsg("  Raw (AO) : " + String(aoVal));
  sendMsg("  Status   : " + status);
}

// --- Read ALL Sensors in sequence ---
void readAllSensors() {
  sendMsg("======= ALL SENSORS =======");
  readDHT11();
  readMQ2();
  readSoilMoisture();
  readLightSensor();
  readFlameSensor();
  readVibrationSensor();
  sendMsg("===========================");
}
