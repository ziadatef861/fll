// ─────────────────────────────────────────────
//  Libraries
// ─────────────────────────────────────────────
#include <DHT.h>

// ─────────────────────────────────────────────
//  PIN DEFINITIONS
// ─────────────────────────────────────────────
#define RELAY_LEFT_FWD   2
#define RELAY_LEFT_BWD   3
#define RELAY_RIGHT_FWD  4
#define RELAY_RIGHT_BWD  5

#define DHT_PIN          6
#define DHT_TYPE         DHT11

#define VIBRATION_DO     7
#define VIBRATION_AO     A4

#define MQ2_DO           8
#define MQ2_AO           A0

#define SOIL_DO          9
#define SOIL_AO          A1

#define COLOR_S0        12
#define COLOR_S1        13
#define COLOR_S2        A2   
#define COLOR_S3        A3   
#define COLOR_OUT        3   

// ─────────────────────────────────────────────
//  OBJECTS
// ─────────────────────────────────────────────
DHT dht(DHT_PIN, DHT_TYPE);

// ─────────────────────────────────────────────
//  SETUP
// ─────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  dht.begin();

  // Relay output pins — start HIGH (relays OFF)
  pinMode(RELAY_LEFT_FWD,  OUTPUT); 
  digitalWrite(RELAY_LEFT_FWD,  HIGH);
  pinMode(RELAY_LEFT_BWD,  OUTPUT); 
  digitalWrite(RELAY_LEFT_BWD,  HIGH);
  pinMode(RELAY_RIGHT_FWD, OUTPUT); 
  digitalWrite(RELAY_RIGHT_FWD, HIGH);
  pinMode(RELAY_RIGHT_BWD, OUTPUT); 
  digitalWrite(RELAY_RIGHT_BWD, HIGH);

  // Sensor digital input pins
  pinMode(VIBRATION_DO, INPUT);
  pinMode(MQ2_DO,       INPUT);
  pinMode(SOIL_DO,      INPUT);

  // TCS3200 Color Sensor pins
  pinMode(COLOR_S0, OUTPUT);
  pinMode(COLOR_S1, OUTPUT);
  pinMode(COLOR_S2, OUTPUT);
  pinMode(COLOR_S3, OUTPUT);
  pinMode(COLOR_OUT, INPUT);

  digitalWrite(COLOR_S0, HIGH);
  digitalWrite(COLOR_S1, LOW);
}

//─────────────────────────────────────────────
//  MAIN LOOP
// ─────────────────────────────────────────────

void loop() {
  if (Serial.available()) {
    char cmd = (char)Serial.read();
    switch (cmd) {
      case 'F': moveForward(); break;
      case 'B': moveBackward(); break;
      case 'L': turnLeft(); break;
      case 'R': turnRight(); break; 
      case 'S': stopMotors(); break;
      case '1': readColorSensor(); break;
      case '2': readDHT11(); break;
      case '3': readMQ2(); break;
      case '4': readSoilMoisture(); break;
      case '5': readVibration(); break;
      case '0': break;
    }
  }
}

// ─────────────────────────────────────────────
//  UTILITY: PRINT TO SERIAL MONITOR
// ─────────────────────────────────────────────

void printMsg(String msg) {
  Serial.println(msg);
}

// ─────────────────────────────────────────────
//  MOTOR CONTROL FUNCTIONS
// ─────────────────────────────────────────────
void stopMotors() {
  digitalWrite(RELAY_LEFT_FWD,  HIGH);  // OFF
  digitalWrite(RELAY_LEFT_BWD,  HIGH);  // OFF
  digitalWrite(RELAY_RIGHT_FWD, HIGH);  // OFF
  digitalWrite(RELAY_RIGHT_BWD, HIGH);  // OFF
}
void moveForward() {
  stopMotors();
  digitalWrite(RELAY_LEFT_FWD,  LOW);   
  digitalWrite(RELAY_RIGHT_FWD, LOW);   
}
void moveBackward() {
  stopMotors();
  digitalWrite(RELAY_LEFT_BWD,  LOW);   
  digitalWrite(RELAY_RIGHT_BWD, LOW);   
}
void turnLeft() {
  stopMotors();
  digitalWrite(RELAY_RIGHT_FWD, LOW);
}
void turnRight() {
  stopMotors();
  digitalWrite(RELAY_LEFT_FWD, LOW);
}

// ─────────────────────────────────────────────
//  SENSOR FUNCTIONS
// ─────────────────────────────────────────────
void readColorSensor() {
  int red, green, blue;

  digitalWrite(COLOR_S2, LOW);
  digitalWrite(COLOR_S3, LOW);
  red = pulseIn(COLOR_OUT, LOW);

  digitalWrite(COLOR_S2, HIGH);
  digitalWrite(COLOR_S3, HIGH);
  green = pulseIn(COLOR_OUT, LOW);

  digitalWrite(COLOR_S2, LOW);
  digitalWrite(COLOR_S3, HIGH);
  blue = pulseIn(COLOR_OUT, LOW);

  int r = map(red,   20, 200, 255, 0);
  int g = map(green, 20, 200, 255, 0);
  int b = map(blue,  20, 200, 255, 0);

  r = constrain(r, 0, 255);
  g = constrain(g, 0, 255);
  b = constrain(b, 0, 255);

  Serial.print("  Red   (raw): "); Serial.print(red);   Serial.print("  →  R: "); Serial.println(r);
  Serial.print("  Green (raw): "); Serial.print(green); Serial.print("  →  G: "); Serial.println(g);
  Serial.print("  Blue  (raw): "); Serial.print(blue);  Serial.print("  →  B: "); Serial.println(b);

  String dominantColor = "Unknown";
  if (r > g && r > b)       dominantColor = "RED";
  else if (g > r && g > b)  dominantColor = "GREEN";
  else if (b > r && b > g)  dominantColor = "BLUE";
  else if (r > 200 && g > 200 && b > 200) dominantColor = "WHITE";
  else if (r < 50  && g < 50  && b < 50)  dominantColor = "BLACK";

  Serial.print("  Detected Color: ");
  Serial.println(dominantColor);
  Serial.println("-----------------------------");
}
void readDHT11() {
  float temp = dht.readTemperature();
  float hum  = dht.readHumidity();

  if (isnan(temp) || isnan(hum)) {
    Serial.println("  [ERROR] DHT11 not responding!");
    Serial.println("  Check: DATA pin wired to D6, 10kΩ pull-up resistor present.");
    return;
  }

  Serial.print("  Temperature : ");
  Serial.print(temp, 1);
  Serial.println(" °C");

  Serial.print("  Humidity    : ");
  Serial.print(hum, 1);
  Serial.println(" %");

}
void readMQ2() {
  int  aoVal = analogRead(MQ2_AO);
  int  doVal = digitalRead(MQ2_DO);

  int ppm = map(aoVal, 0, 1023, 0, 10000);

  Serial.print("  Raw AO Value   : "); Serial.print(aoVal); Serial.println(" / 1023");
  Serial.print("  Approx. PPM    : "); Serial.println(ppm);
  Serial.print("  DO Threshold   : ");

  Serial.print("  Air Quality    : ");
  if      (aoVal < 200)  Serial.println("Excellent");
  else if (aoVal < 400)  Serial.println("Good");
  else if (aoVal < 600)  Serial.println("Moderate");
  else if (aoVal < 800)  Serial.println("Poor");
  else                   Serial.println("Hazardous!");
  Serial.println("-----------------------------");
}



void readSoilMoisture() {
  int  aoVal = analogRead(SOIL_AO);
  int  doVal = digitalRead(SOIL_DO);

  int moisturePct = map(aoVal, 1023, 0, 0, 100);
  moisturePct = constrain(moisturePct, 0, 100);

  Serial.print("  Raw AO Value   : "); Serial.println(aoVal);
  Serial.print("  Moisture Level : "); Serial.print(moisturePct); Serial.println(" %");
  Serial.print("  DO Status      : ");
  Serial.println((doVal == LOW) ? "WET  (above threshold)" : "DRY  (below threshold)");

  Serial.print("  Condition      : ");
  if      (moisturePct < 20)  Serial.println("Very Dry  — Needs watering!");
  else if (moisturePct < 40)  Serial.println("Dry");
  else if (moisturePct < 70)  Serial.println("Moist — Optimal");
  else                        Serial.println("Very Wet / Waterlogged");
  Serial.println("-----------------------------");
}




void readVibration() {
  int  doVal = digitalRead(VIBRATION_DO);

  Serial.print("  DO Status    : ");
  Serial.println((doVal == HIGH) ? "!! VIBRATION DETECTED !!" : "Stable — No vibration");
  Serial.println("-----------------------------");
}


