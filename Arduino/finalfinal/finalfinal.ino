#include <DHT.h>

#define RELAY_LEFT_FWD   2
#define RELAY_LEFT_BWD   3
#define RELAY_RIGHT_FWD  4
#define RELAY_RIGHT_BWD  5

#define DHT_PIN          6
#define DHT_TYPE         DHT11

#define VIBRATION_DO     7
#define MQ2_DO           8
#define MQ2_AO           A0
#define SOIL_DO          9
#define SOIL_AO          A1

#define COLOR_S0        12
#define COLOR_S1        13
#define COLOR_S2        A2   
#define COLOR_S3        A3   
#define COLOR_OUT        1   

DHT dht(DHT_PIN, DHT_TYPE);

void setup() {
  Serial.begin(9600);
  dht.begin();

  pinMode(RELAY_LEFT_FWD,  OUTPUT);
  pinMode(RELAY_LEFT_BWD,  OUTPUT);
  pinMode(RELAY_RIGHT_FWD, OUTPUT);
  pinMode(RELAY_RIGHT_BWD, OUTPUT);

  pinMode(VIBRATION_DO, INPUT);
  pinMode(MQ2_DO,       INPUT);
  pinMode(SOIL_DO,      INPUT);

  pinMode(COLOR_S0, OUTPUT);
  pinMode(COLOR_S1, OUTPUT);
  pinMode(COLOR_S2, OUTPUT);
  pinMode(COLOR_S3, OUTPUT);
  pinMode(COLOR_OUT, INPUT);

  digitalWrite(COLOR_S0, HIGH);
  digitalWrite(COLOR_S1, LOW);
  
  stopMotors();
}

void loop() {
  if (Serial.available() > 0) {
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
    }
  }
}

void stopMotors() {
  digitalWrite(RELAY_LEFT_FWD,  HIGH);
  digitalWrite(RELAY_LEFT_BWD,  HIGH);
  digitalWrite(RELAY_RIGHT_FWD, HIGH);
  digitalWrite(RELAY_RIGHT_BWD, HIGH);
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
  digitalWrite(RELAY_LEFT_BWD,  LOW);
}

void turnRight() {
  stopMotors();
  digitalWrite(RELAY_LEFT_FWD, LOW);
  digitalWrite(RELAY_RIGHT_BWD, LOW);
}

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

  Serial.print("Color: R:"); Serial.print(red); Serial.print(" G:"); Serial.print(green); Serial.print(" B:"); Serial.println(blue);
}

void readDHT11() {
  float temp = dht.readTemperature();
  float hum  = dht.readHumidity();
  if (isnan(temp) || isnan(hum)) {
    Serial.println("DHT11 Error");
  } else {
    Serial.print("Temp: "); Serial.print(temp, 1);
    Serial.print("C, Hum: "); Serial.print(hum, 1); Serial.println("%");
  }
}

void readMQ2() {
  int aoVal = analogRead(MQ2_AO);
  Serial.print("Gas Level: "); Serial.println(aoVal);
}

void readSoilMoisture() {
  int aoVal = analogRead(SOIL_AO);
  int moisturePct = map(aoVal, 1023, 0, 0, 100);
  Serial.print("Soil: "); Serial.print(moisturePct); Serial.println("%");
}

void readVibration() {
  int doVal = digitalRead(VIBRATION_DO);
  if (doVal == HIGH) Serial.println("Vibration Detected!");
  else Serial.println("Stable");
}